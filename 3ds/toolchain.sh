#!/bin/bash
# Gets and builds everything needed for the 3DS version, from source, into 3ds/tc (about 10 minutes, once).
# Ubuntu packages first:
#   sudo apt install gcc-arm-none-eabi g++ make autoconf automake texinfo bison flex git python3-pip
#   pip install playwright numpy && playwright install chromium
set -e
cd "$(dirname "$0")"; mkdir -p tc/ob/ctru tc/nb; cd tc; TC=$PWD
while read -r n url rev; do [ -d "$n" ] || { git init -q "$n"; git -C "$n" fetch -q --depth 1 "$url" "$rev"; git -C "$n" checkout -q FETCH_HEAD; }; done <<'L'
libctru https://github.com/devkitPro/libctru b6a148795aa173d5708ddf8352bc6411c1671fad
3dstools https://github.com/devkitPro/3dstools 718d6f2330dbef9dd5726573392425dcbd451677
Project_CTR https://github.com/3DSGuy/Project_CTR d52c2b0e788c2d085763d7c5dcc4b2edd9ffb7d8
devkitarm-crtls https://github.com/devkitPro/devkitarm-crtls 1c0c10257c44bbb5a433453bb6bba91582825492
buildscripts https://github.com/devkitPro/buildscripts 86d3506510de0f86d7561936dc0d18d71969cf6c
newlib https://github.com/devkitPro/newlib b14e2e7d15a8f4ef4829d797692b42541c61e0ed
bannertool https://github.com/diasurgical/bannertool 16d8c5a0ce02a5e06e64ab42275132fca57c04a2
general-tools https://github.com/devkitPro/general-tools 46086605cdc63fb02ba0ed08cdc00801ba00c6f0
zlib https://github.com/madler/zlib 3a4e51569cbdf19726935cd308e69d395d051935
L
. ../flags.sh
# the C library, with the devkitPro changes
[ -d newlib/libgloss/libsysbase ] || (cd newlib && patch -p1 -s < ../buildscripts/patches/newlib-4.6.0.20260123-5.patch)
[ -f dk/arm-none-eabi/lib/libsysbase.a ] || (cd nb && CFLAGS_FOR_TARGET="-O2 -ffunction-sections -fdata-sections $ARCH" ../newlib/configure --disable-newlib-supplied-syscalls --enable-newlib-mb --disable-newlib-wide-orient --enable-newlib-register-fini --disable-multilib --target=arm-none-eabi --prefix="$TC/dk" >log.txt 2>&1 && make -j"$(nproc)" MAKEINFO=true >>log.txt 2>&1 && make install MAKEINFO=true >>log.txt 2>&1)
# tools
[ -x 3dstools/3dsxtool ] || (cd 3dstools && ./autogen.sh && ./configure && make) >/dev/null 2>&1
[ -x Project_CTR/makerom/bin/makerom ] || (cd Project_CTR/makerom && make deps && make) >/dev/null 2>&1
[ -x bannertool_ ] || g++ -O2 -w -DVERSION_MAJOR=1 -DVERSION_MINOR=2 -DVERSION_MICRO=0 -o bannertool_ bannertool/source/*.cpp bannertool/source/3ds/*.cpp bannertool/source/pc/*.cpp -x c bannertool/source/pc/stb_image.c bannertool/source/pc/stb_vorbis.c
# the 3DS library
gcc -w -DPACKAGE_STRING='"bin2s"' -DPACKAGE_BUGREPORT='""' -o bin2s general-tools/bin2s.c
cd libctru/libctru
$TC/bin2s -a 4 -H $TC/ob/ctru/default_font_bin.h data/default_font.bin > $TC/ob/ctru/default_font_bin.s
arm-none-eabi-as -march=armv6k -mfloat-abi=hard -mfpu=vfpv2 -o $TC/ob/ctru/default_font_bin.o $TC/ob/ctru/default_font_bin.s 2>/dev/null
for f in $(find source -name '*.c' -o -name '*.s' -o -name '*.cpp'); do case $f in *.s) l="$CC -x assembler-with-cpp";; *.c) l="$CC -x c";; *) l="${CC/gcc/g++} -fno-rtti -fno-exceptions -std=gnu++11";; esac; $l -O2 -w -I$TC/ob/ctru -c $f -o $TC/ob/ctru/$(echo $f | tr / _).o; done
rm -f $TC/ob/libctru.a; arm-none-eabi-ar rcs $TC/ob/libctru.a $TC/ob/ctru/*.o
$CC -x assembler-with-cpp -c $TC/devkitarm-crtls/3dsx_crt0.s -o $TC/ob/crt0.o
cd $TC; for f in adler32 crc32 inflate inffast inftrees uncompr zutil; do $CC -O2 -w -c zlib/$f.c -o ob/$f.o; done
echo "Tools are ready."
