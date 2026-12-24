#!/bin/sh
# Compiles the headless player when needed and runs a script: run.sh OUT_DIR [SAVE] < script
# EPISODE=2 run.sh ... plays another cartridge.
set -e
root=$(cd "$(dirname "$0")/../.." && pwd); out=$1; mkdir -p "$out"
ep=${EPISODE:-1}; [ "$ep" = 1 ] && ep=; rom=$root/pokesaga$ep; sym=sym$ep.txt
[ "$out/play" -nt "$root/tools/saga/play.c" ] || gcc -O2 -o "$out/play" "$root/tools/saga/play.c" -lmgba
[ "$out/$sym" -nt "$rom.elf" ] || { arm-none-eabi-nm "$rom.elf" > "$out/$sym.$$" && mv "$out/$sym.$$" "$out/$sym"; }
cd "$out" && ./play "$rom.gba" "$sym" $2
