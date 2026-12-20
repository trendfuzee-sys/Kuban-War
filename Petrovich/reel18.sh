set -eu
sed 's/extern B assets\[\];/static B *assets;/;s/"test.h"/"video18.h"/' game.c > video18.c
sed '/ init();frame/,$d; /int main()/i#include "reel18.h"' test.h > video18.h
echo ' init();reel18();}' >> video18.h
gcc -O2 -fno-strict-aliasing -fshort-wchar -fno-math-errno video18.c -o video18 -l:libEGL.so.1 -l:libGL.so.1
EGL_PLATFORM=surfaceless ./video18 | ffmpeg -loglevel error -y -f rawvideo -pix_fmt rgb24 -s 960x540 -r 24 -i - -vf vflip -pix_fmt yuv420p -vcodec libx264 -crf 16 -preset ultrafast -movflags +faststart KubanWar-1.8.mp4
