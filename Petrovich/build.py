#!/usr/bin/env python3
"""Build a native Win64 executable using Linux GCC (x86-64) and GNU PE binutils.

Run in the directory containing game.c and the packed data file. This project
uses only declared system imports, no C runtime library. Script generates
build-time import archives inside a temporary working directory.
"""
import os
from pathlib import Path
import re
import shutil
import struct
import subprocess
import tempfile

ROOT = Path.cwd()
OUTPUT = 'KubanWar-3.0.exe'
KERNEL=set("""
CreateThread CreateFileMappingW MapViewOfFile UnmapViewOfFile GetDiskFreeSpaceExW SetFilePointer DeleteFileW
 GetTickCount64 GetTickCount CreateFileW CreateFileA ReadFile WriteFile
 CloseHandle MoveFileExW MoveFileW GetLastError DeleteFileW Sleep ExitProcess
 GetModuleHandleW GetModuleHandleA GetModuleFileNameW GetModuleFileNameA
 QueryPerformanceCounter QueryPerformanceFrequency GetFileSize GetFileSizeEx
 GetFileAttributesW CreateDirectoryW GetCurrentDirectoryW SetCurrentDirectoryW
 FlushFileBuffers GetEnvironmentVariableW SetFilePointer SetFilePointerEx
 GetProcessHeap HeapAlloc HeapFree HeapReAlloc GlobalAlloc GlobalFree
 VirtualAlloc VirtualFree MultiByteToWideChar WideCharToMultiByte
""".split())
GDI=set("""
 SwapBuffers SetPixelFormat ChoosePixelFormat DescribePixelFormat
 CreateFontW CreateFontA SelectObject DeleteObject CreateCompatibleDC
 DeleteDC CreateDIBSection SetBkMode SetTextColor TextOutW GetTextExtentPoint32W
""".split())
def library(sym):
    if sym in KERNEL: return "kernel32"
    if sym in GDI: return "gdi32"
    if sym.startswith(("gl","wgl")): return "opengl32"
    if sym.startswith(("waveOut","PlaySound","timeBeginPeriod","timeEndPeriod",
                       "timeGetTime","mciSendString","sndPlaySound")): return "winmm"
    if sym.startswith("SHGet"): return "shell32"
    if not re.fullmatch(r"[A-Z][A-Za-z0-9_]*",sym):
        raise ValueError(f"unresolved symbol {sym}, please define freestanding function")
    return "user32"

def call(*args):
    subprocess.run(args,check=True)
def capture(*args):
    return subprocess.check_output(args,text=True)

def convert(source,dest):
    """Emit AMD64 COFF for the ELF relocations used by game.c."""
    raw=Path(source).read_bytes()
    if raw[:6]!=b'\x7fELF\x02\x01' or struct.unpack_from('<H',raw,18)[0]!=62:
        raise ValueError("Expected x86-64 little endian ELF")
    off=struct.unpack_from('<Q',raw,40)[0]
    count=struct.unpack_from('<H',raw,60)[0]
    sec=[struct.unpack_from('<IIQQQQIIQQ',raw,off+64*i) for i in range(count)]
    def content(i):
        return raw[sec[i][4]:sec[i][4]+sec[i][5]]
    order=[i for i,a in enumerate(sec) if a[2]&2 and a[5]]
    strings=bytearray(4)
    def name(n):
        if len(n)<=8: return n.ljust(8,b'\0')
        at=len(strings)
        strings.extend(n+b'\0')
        return struct.pack('<II',0,at)
    table=bytearray()
    remap={}
    for i,a in enumerate(sec):
        if a[1]!=2: continue
        st=content(a[6])
        for j,(k,info,vis,idx,val,size) in enumerate(struct.iter_unpack('<IBBHQQ',content(i))):
            if j==0 or (idx and idx not in order): continue
            remap[j]=len(table)//18
            label=st[k:st.index(b'\0',k)] or f'sec{idx}'.encode()
            table+=name(label)+struct.pack('<IhHBB',val,order.index(idx)+1 if idx else 0,
                                         0,2 if info>>4 else 3,0)
    body=bytearray()
    headers=bytearray()
    base=20+40*len(order)
    for i in order:
        a=sec[i]
        code,zero=a[2]&4,a[1]==8
        label=('.text' if code else '.bss' if zero else '.data' if a[2]&1 else '.rdata')+str(i)
        flags=0x60500020 if code else 0xc0700080 if zero else 0xc0700040 if a[2]&1 else 0x40700040
        buf=bytearray() if zero else bytearray(content(i))
        rel=bytearray()
        for j,r in enumerate(sec):
            if r[1]!=4 or r[7]!=i: continue
            for addr,info,addend in struct.iter_unpack('<QQq',content(j)):
                typ=info&0xffffffff
                if typ not in (2,4,1): raise ValueError(f"unexpected ELF relocation type {typ}")
                # ELF PC-relative references measure from field start, COFF from field end.
                struct.pack_into('<q' if typ==1 else '<i',buf,addr,addend if typ==1 else addend+4)
                rel+=struct.pack('<IIH',addr,remap[info>>32],1 if typ==1 else 4)
        ptr=base+len(body)
        headers+=struct.pack('<8sIIIIIIHHI',label.encode(),0,0,a[5],0 if zero else ptr,
                             ptr+len(buf) if rel else 0,0,len(rel)//10,0,flags)
        body+=buf+rel
    struct.pack_into('<I',strings,0,len(strings))
    Path(dest).write_bytes(struct.pack('<HHIIIHH',0x8664,len(order),0,base+len(body),
                                      len(table)//18,0,0)+headers+body+table+strings)

def verify(binary,libs):
    dump=capture("objdump","-p",binary)
    if "pei-x86-64" not in dump or "(Windows GUI)" not in dump:
        raise RuntimeError("Incorrect PE architecture or subsystem")
    actual={}
    current=None
    for line in dump.splitlines():
        if "DLL Name: " in line:
            current=line.split("DLL Name: ")[1].strip().lower().removesuffix(".dll")
            actual[current]=set()
        elif current is not None:
            match=re.fullmatch(r"\s*[0-9a-f]+\s+(?:<none>\s+)?[0-9a-f]+\s+([A-Za-z_][A-Za-z0-9_]*)\s*",line)
            if match:actual[current].add(match[1])
            elif not line.strip():current=None
    if actual!=libs: raise RuntimeError(f"PE import mismatch: expected {libs}, got {actual}")
    print("Validated imports:",', '.join(f"{n}.dll ({len(v)})" for n,v in sorted(libs.items())))

def main():
    with tempfile.TemporaryDirectory(dir=ROOT,prefix='.cross-') as tmp:
        os.chdir(tmp)
        Path("checksum.c").write_text("""
#include <stdio.h>
int main(void){
 static unsigned char buf[1048576];
 unsigned sum=2166136261u;
 size_t n;
 while((n=fread(buf,1,sizeof buf,stdin)))
  for(size_t i=0;i<n;i++)sum=(sum^buf[i])*16777619u;
 printf("%u",sum);
 return ferror(stdin)!=0;
}
""")
        call("gcc","-O3","checksum.c","-o","checksum")
        data=ROOT/'data'
        with data.open("rb") as src:
            checksum=int(subprocess.check_output(["./checksum"],stdin=src))
        district=ROOT/'district30.bin'
        with district.open('rb') as src:
            fnv=int(subprocess.check_output(["./checksum"],stdin=src))
        print("District bytes",district.stat().st_size,flush=True)
        print("Resource bytes and checksum:",data.stat().st_size,checksum,flush=True)
        call("gcc",ROOT/"game.c",f"-DWORLD_BYTES={district.stat().st_size}u",f"-DWORLD_FNV={fnv}u",f"-DPACK_BYTES={data.stat().st_size}u",f"-DPACK_FNV={checksum}u","-c","-o","game.o","-D_WIN32","-D_WIN64","-mabi=ms",
             "-maccumulate-outgoing-args","-mno-red-zone","-O2","-ffreestanding",
             "-fshort-wchar","-fno-stack-protector","-fno-asynchronous-unwind-tables",
             "-fpie","-fno-jump-tables","-fno-tree-switch-conversion","-fno-ident",
             "-fno-strict-aliasing","-fno-math-errno","-Wall","-Wno-misleading-indentation")
        convert("game.o","game.obj")
        libs={}
        for line in capture("nm","-u","game.o").splitlines():
            sym=line.split()[-1]
            if sym!="assets": libs.setdefault(library(sym),set()).add(sym)
        for lib,names in libs.items():
            ordered=sorted(names)
            Path("stub.def").write_text("LIBRARY "+lib+".dll\nEXPORTS\n"+"\n".join(ordered)+"\n")
            Path("stub.c").write_text("".join("void "+n+"(){}\n" for n in ordered))
            call("gcc","-c","-fno-asynchronous-unwind-tables","-fno-ident","stub.c")
            call("objcopy","-O","pe-x86-64","stub.o","stub.obj")
            call("ld","-mi386pep","--dll","-e","0","stub.obj","stub.def",
                 "--out-implib",lib+".a","-o","stub.dll")

        call("ld","-mi386pep","--subsystem","windows:6.0","--major-os-version","6",
             "-e","start","--nxcompat","--dynamicbase","--no-insert-timestamp",
             "--no-keep-memory","-s","-o",OUTPUT,"game.obj",*[k+".a" for k in libs])
        verify(OUTPUT,libs)
        assert Path(OUTPUT).stat().st_size<4*1024*1024
        os.replace(OUTPUT,ROOT/OUTPUT)
        os.chdir(ROOT)
    print(ROOT/OUTPUT,(ROOT/OUTPUT).stat().st_size,"bytes")

if __name__=="__main__":main()
