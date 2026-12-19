set -eu
sed 's/extern B assets\[\];/static B *assets;/;s/"test.h"/"video17.h"/' game.c > video17.c
sed '/ init();frame/,$d; /int main()/i#include "reel17.h"' test.h > video17.h
echo ' init();reel17();}' >> video17.h
gcc -O2 -fno-strict-aliasing -fshort-wchar -fno-math-errno video17.c -o video17 -l:libEGL.so.1 -l:libGL.so.1
EGL_PLATFORM=surfaceless ./video17 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 960x540 -r 24 -i - -vf vflip -pix_fmt yuv420p -vcodec libx264 -crf 16 -preset ultrafast -movflags +faststart KubanWar-1.7.mp4
