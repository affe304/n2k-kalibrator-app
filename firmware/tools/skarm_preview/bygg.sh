#!/bin/sh
# Ritar skärmkalibratorns sidor med exempeldata till PNG (Linux, g++, Python med numpy och Pillow).
# Hämtar LovyanGFX 1.2.7 första gången. Kör från repots rot: sh firmware/tools/skarm_preview/bygg.sh
set -e
D=$(cd "$(dirname "$0")" && pwd); SRC="$D/../../src"; W="${TMPDIR:-/tmp}/skarm_preview"
mkdir -p "$W"; cd "$W"
[ -d LovyanGFX ] || git clone -q --depth 1 --branch 1.2.7 https://github.com/lovyan03/LovyanGFX.git
L="$W/LovyanGFX/src"
if [ ! -f lgfx.a ]; then
  for f in $L/lgfx/Fonts/efont/*.c $L/lgfx/Fonts/IPA/*.c; do gcc -c -O0 -w "$f" -o "$(basename "$f").o"; done
  g++ -O1 -std=c++17 -w -DLGFX_LINUX_FB -I"$L" -c $L/lgfx/v1/*.cpp $L/lgfx/v1/misc/*.cpp $L/lgfx/v1/panel/*.cpp $L/lgfx/v1/touch/*.cpp $L/lgfx/utility/*.c* $L/lgfx/v1/platforms/framebuffer/*.cpp
  ar rcs lgfx.a *.o
fi
g++ -O1 -std=c++17 -w -DLGFX_LINUX_FB -I"$L" -I"$SRC" "$D/prev.cpp" lgfx.a -o prev -lpthread
for p in 0 1 2 3 4 6 7 8 9; do ./prev $p; done
python3 "$D/conv.py" p*.raw
echo "Bilderna ligger i $W (p0 vind, p1 prestanda, p2 race, p3 spår, p4 status, p8 firande, p9 startbild)"
