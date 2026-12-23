# compiler settings for the ARM11 processor of the 3DS (TC is the folder made by toolchain.sh)
ARCH="-march=armv6k -mtune=mpcore -mfloat-abi=hard -mfpu=vfpv2 -mtp=soft"
CC="arm-none-eabi-gcc $ARCH -nostdinc -isystem $(arm-none-eabi-gcc -print-file-name=include) -isystem $(arm-none-eabi-gcc -print-file-name=include-fixed) -isystem $TC/dk/arm-none-eabi/include -mword-relocations -ffunction-sections -fdata-sections -D__3DS__ -DPATH_MAX=1024 -I$TC/libctru/libctru/include"
