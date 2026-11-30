#!/bin/bash

gcc src/main/main.c -o ./builds/linux/AES_gnu-x64 -lSDL3 -lGL -lm -O3 -g # linux x64

gcc src/main/main.c -m32 -o ./builds/linux/AES_gnu-x32 -lSDL3 -lGL -lm -O3 -g # linux i686

emcc src/main/main.c -o ./builds/web/index.js --use-port=sdl3 -sMIN_WEBGL_VERSION=2 -sMAX_WEBGL_VERSION=2 -s INITIAL_MEMORY=256mb -s TOTAL_STACK=64mb -DSDL_THREADS-ON -pthread -sPTHREAD_POOL_SIZE=navigator.hardwareConcurrency -O3 -g -sALLOW_MEMORY_GROWTH=1 --embed-file data/ --embed-file src/ # web -flto --closure=1

x86_64-w64-mingw32-gcc src/main/main.c -o ./builds/win-x64/AES_win-x64 -lSDL3 -lopengl32 -lm -O3 -g # win x64

i686-w64-mingw32-gcc src/main/main.c -m32 -o ./builds/win-x32/AES_win-x32 -lSDL3 -lopengl32 -lm -O3 -g # win32

# https://clang.llvm.org/docs/CrossCompilation.html
#clang src/main/main.c -o ./builds/linux/AES_gnu-arm64 -lSDL3 -lGL -lm -O3 -g -target aarch64-linux-gnu

#clang src/main/main.c -o ./builds/linux/AES_gnu-arm64 -lSDL3 -lGL -lm -O3 -g -target arm-linux-gnueabi

#clang src/main/main.c -o ./builds/bsd/AES_bsd-x64 -lSDL3 -lGL -lm -O3 -g -target x86_64-pc-freebsd

#clang src/main/main.c -o ./builds/bsd/AES_bsd-arm64 -lSDL3 -lGL -lm -O3 -g -target arm-unknown-freebsd

#clang src/main/main.c -o ./builds/win-arm64/AES_win-arm64 -lSDL3 -lopengl32 -lm -O3 -g -target arm-pc-win32
