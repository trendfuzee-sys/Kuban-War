#!/usr/bin/env bash
set -euo pipefail
mkdir work
cd work
mkdir engine casc sdk port2
cp ../{*.c,*.cpp,*.h,*.rc,modify.py} port2/
base64 -d ../icon.b64 > port2/kw.ico
curl -fsSL https://codeload.github.com/corepunch/open-realm/tar.gz/35fef8151db6fe82729cedb6ff93df2fa29033bc | tar xz -C engine --strip-components=1
curl -fsSL https://codeload.github.com/ladislav-zezula/CascLib/tar.gz/52f2edcfad3bf8ba5d88154ae6a1b79348fbe779 | tar xz -C casc --strip-components=1
for pkg in SDL2-2.32.10-1 libepoxy-1.5.10-7 zlib-1.4-3; do
 curl -fsSL "https://repo.msys2.org/mingw/mingw64/mingw-w64-x86_64-$pkg-any.pkg.tar.zst" | tar --zstd -x -C sdk mingw64
done
cat > env.sh <<'SETUP'
export TMPDIR=$PWD SD=$PWD/sdk/mingw64
export CC=x86_64-w64-mingw32-gcc-posix CXX=x86_64-w64-mingw32-g++-posix
SETUP
source env.sh
python3 -c 'from pathlib import Path
for p in Path("casc").glob("sources-c*"):
 p.write_text(p.read_text().replace(chr(92),"/"))'
$CC -O2 -Icasc/src -c casc/sources-c.c -o cascc.o
$CXX -O2 -Icasc/src -c casc/sources-cpp.cpp -o cascpp.o
$CXX -O2 -Icasc/src -c port2/storage.cpp -o store.o
(cd engine
 python3 ../port2/modify.py
 mkdir -p build/bin
 gcc -I. tools/img2sysfont.c -o build/bin/img2sysfont.exe -lm
 make -j4 BUILD=release OS=Windows_NT FFMPEG=0 CC="$CC -I$SD/include -L$SD/lib -Wno-error=incompatible-pointer-types" openwarcraft3
 gcc -I. -Ishared -Ishared/types ../port2/check.c common/mpq.c vendor/blast/blast.c -lz -lm -o ../readmaps)
cp ../{story.json,main.json,mainstory.py,core.j,build.py} .
python3 ../media.py
python3 build.py
bash ../linkkw
./readmaps KubanEcho/*.w3x
mkdir -p Kuban2/{share,Maps/Kuban,Licenses}
cp engine/build/bin/KubanWar2.exe engine/build/lib/*.dll "$SD"/bin/{SDL2,libepoxy-0,libz-1}.dll Kuban2/
cp "$($CC -print-file-name=libgcc_s_seh-1.dll)" "$($CC -print-file-name=libwinpthread-1.dll)" Kuban2/
cp -r engine/build/share/{fonts,warcraft-3} Kuban2/share/
cp KubanEcho/*.w3x Kuban2/Maps/Kuban/
cp ../START.txt chapters.txt dialogues.txt Kuban2/
cp engine/LICENSE Kuban2/Licenses/OpenRealm.txt
cp casc/LICENSE Kuban2/Licenses/CascLib.txt
cp -r "$SD"/share/licenses/* Kuban2/Licenses/
