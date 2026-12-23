#!/bin/bash
# Builds One-bit-World.3dsx and One-bit-World.cia into 3ds/build. Run toolchain.sh once before.
# "build.sh data" also makes the pictures and texts again from ../index.html (about 10 minutes).
set -e
cd "$(dirname "$0")"; H=$PWD; TC=$H/tc; . ./flags.sh; mkdir -p build/obj build/shots; cd build
if [ "$1" = data ] || [ ! -f romfs/world.bin ]; then python3 $H/tools/mkbake.py; python3 $H/tools/pack.py; python3 $H/tools/pack2.py; fi
I="-I$H/src -I. -I$TC/zlib"
$CC -O3 -w -ffast-math $I -c $H/src/game.c -o obj/game.o
$CC -O2 -w $I -c $H/src/main3ds.c -o obj/main.o
LG=$(arm-none-eabi-gcc $ARCH -print-libgcc-file-name); D=$(dirname $LG); L=$TC/dk/arm-none-eabi/lib
arm-none-eabi-ld --no-warn-rwx-segments --no-warn-execstack -T $TC/devkitarm-crtls/3dsx.ld -d --emit-relocs --use-blx --gc-sections -o game.elf $TC/ob/crt0.o $D/crti.o $D/crtbegin.o obj/game.o obj/main.o $TC/ob/{adler32,crc32,inflate,inffast,inftrees,uncompr,zutil}.o --start-group $TC/ob/libctru.a $L/libsysbase.a $L/libc.a $L/libm.a $LG --end-group $D/crtend.o $D/crtn.o
$TC/bannertool_ makesmdh -s "One-bit World" -l "One-bit World: 66 cities, the Moon and Mars" -p "tim3tr4veler" -i $H/art/icon.png -o obj/icon.smdh >/dev/null
$TC/bannertool_ makebanner -i $H/art/banner.png -a $H/art/jingle.wav -o obj/banner.bnr >/dev/null
$TC/3dstools/3dsxtool game.elf One-bit-World.3dsx --smdh=obj/icon.smdh --romfs=romfs
arm-none-eabi-strip -o obj/s.elf game.elf
$TC/Project_CTR/makerom/bin/makerom -f cia -o One-bit-World.cia -elf obj/s.elf -rsf $H/app.rsf -icon obj/icon.smdh -banner obj/banner.bnr -exefslogo -target t
ls -l One-bit-World.*
