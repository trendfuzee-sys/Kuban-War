"""Run extracted objective branches under OpenRealm's VM. No renderer or world."""
import re,sys,subprocess,tempfile
from pathlib import Path
def run(f,negative=False):
 s=f.read_text()
 body=s.split('// objectives\n')[1].split('// end objectives')[0]
 head=s.split('endglobals')[0]
 head='\n'.join(l for l in head.splitlines() if not re.match(r'\s*(unit|dialog|button|quest|timer|effect|sound|group|string) ',l))
 head+='''
    boolean win=false
    boolean fail=false
    boolean secure=false
    boolean alive=true
    integer army=0
    integer gold=0
    integer workers=0
endglobals
native Report takes integer result returns nothing
function ModuloInteger takes integer a, integer b returns integer
    return a-a/b*b
endfunction
function IMaxBJ takes integer a, integer b returns integer
    if a>b then
        return a
    endif
    return b
endfunction
function TestStep takes nothing returns nothing
    local integer i=1
    local integer left=0
    local integer cargo=0
    local integer nearby=army
    local boolean safe=secure
    local boolean close=secure
    set elapsed=elapsed+1
'''
 body=re.sub(r'(?m)^ +(?:call .*|set (?:status|pool|px\[4\]|py\[4\])=.*)$','',body)
 for a,b in [('Live(base)','alive'),('base!=null','true'),('Count(1,GetUnitX(base),GetUnitY(base),600.)','0'),('GetPlayerState(Player(0),PLAYER_STATE_RESOURCE_GOLD)','gold'),("Owned('hpea')",'workers'),("Owned('hbar')",'workers'),('IsUnitInRangeXY(captain,GetUnitX(sites[4]),GetUnitY(sites[4]),600.)','secure')]:
  body=body.replace(a,b)
 body=re.sub(r'Live\(sites\[.*?\]\)','(not secure)',body)
 body=re.sub(r'Live\(people\[.*?\]\)','alive',body)
 body=re.sub(r'Near\(.*?\)','secure',body)
 test='''endfunction
function Check takes nothing returns nothing
    loop
        exitwhen elapsed>=800 or fail or win
        if elapsed==2 then
'''
 if not negative:test+='''
            set secure=true
            set raised=22
            set army=22
            set offered=14
            set workers=6
            set gold=450
'''
 else:test+='            set alive=false\n'
 test+='''
        endif
        call TestStep()
    endloop
    if fail then
        call Report(-1)
    elseif win then
        call Report(elapsed)
    else
        call Report(0)
    endif
endfunction
'''
 with tempfile.NamedTemporaryFile('w',suffix='.j') as tmp:
  tmp.write(head+body+test);tmp.flush()
  r=subprocess.run([sys.argv[1],tmp.name],capture_output=True,text=True,timeout=4)
  assert r.returncode==0 and not r.stderr and r.stdout.strip(),(f,r.stderr[:300],r.returncode)
  return int(r.stdout)
files=sorted(Path('scripts').glob('*.j'))
assert len(files)==60
count=0
for f in files:
 value=run(f)
 assert value>1,(f,value)
 if f.stem in ['Echo12','Echo16','Echo21']:assert value==150
 if f.stem=='Echo22':assert value==300
 if f.stem=='Main19':assert value==480
 if f.stem=='Main34':assert value==72
 # A timer alone is sufficient in some defense missions; base is killed at t=2.
 blocked=run(f,True)
 assert blocked<=0,(f,blocked)
 count+=blocked<0
 print(f.stem,value,'loss' if blocked<0 else 'blocked')
print(len(files),'wins',count,'explicit defeats',len(files)-count,'blocked incomplete goals')
# Execute RaiseCrew counters, resource consumption and grave reuse against
# synthetic nearby graves. Side effects (spawn and visuals) are isolated.
src=Path('scripts/Echo01.j').read_text()
raise_body=src.split('function RaiseCrew takes nothing returns nothing')[1].split('endfunction')[0]
raise_body=raise_body.replace('Count(0,0.,0.,12000.)','army').replace('Near(captain,cx[i],cy[i])','true').replace('bones[i]!=null','false')
raise_body=re.sub(r'(?m)^ +(?:call .*|set bones.*)$','',raise_body)
for mana,army,expected in [(64,0,4),(31,0,1),(15,0,0),(120,29,1),(120,30,0)]:
 test=f'''globals
    integer army={army}
    integer corpses=4
    real pool={mana}.
    integer price=16
    integer raised=0
    boolean array used
    integer array ready
    integer elapsed=0
    integer rest=0
endglobals
native Report takes integer result returns nothing
function ModuloInteger takes integer a, integer b returns integer
    return a-a/b*b
endfunction
function RaiseCrew takes nothing returns nothing
{raise_body}
endfunction
function Check takes nothing returns nothing
    call RaiseCrew()
    if raised=={expected} and pool=={mana-16*expected}. then
        set army=0
        set pool=100.
        call RaiseCrew()
        call Report(raised)
    endif
endfunction
'''
 with tempfile.NamedTemporaryFile('w',suffix='.j') as tmp:
  tmp.write(test);tmp.flush()
  r=subprocess.run([sys.argv[1],tmp.name],capture_output=True,text=True,timeout=4)
  assert r.stdout.strip()=='4' and not r.stderr,(mana,army,r.stderr,r.stdout)
print('RaiseCrew 5 resource, capacity and reuse cases OK')
for f in files:
 s=f.read_text()
 assert 'if not Live(captain) then\n        set defeat=' in s
 assert all(Path('scripts',name+'.j').exists() for name in re.findall(r'ChangeLevel\("Maps/Kuban/(\w+)\.w3x"',s))
 assert s.count('call ChangeLevel(')==(0 if f.stem in ('Main34','Echo26') else 1)
print('60 hero defeat branches present, 58 next-map references resolved')
