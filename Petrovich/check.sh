set -eu
sed 's/extern B assets\[\];/static B *assets;/' game.c > local.c
gcc -O2 -fno-strict-aliasing -fshort-wchar -fno-math-errno local.c -o test -l:libEGL.so.1 -l:libGL.so.1
EGL_PLATFORM=surfaceless ./test
