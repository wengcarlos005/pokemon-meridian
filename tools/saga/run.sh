#!/bin/sh
# Compiles the headless player when needed and runs a script: run.sh OUT_DIR < script
set -e
root=$(cd "$(dirname "$0")/../.." && pwd); out=$1; mkdir -p "$out"
[ "$out/play" -nt "$root/tools/saga/play.c" ] || gcc -O2 -o "$out/play" "$root/tools/saga/play.c" -lmgba
[ "$out/sym.txt" -nt "$root/pokesaga.elf" ] || arm-none-eabi-nm "$root/pokesaga.elf" > "$out/sym.txt"
cd "$out" && ./play "$root/pokesaga.gba" sym.txt
