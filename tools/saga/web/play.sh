#!/bin/sh
# Builds the ROM if needed and serves a private page to play it. docs/saga/JOGAR.md
set -e
cd "$(dirname "$0")/../../.."
echo "Compilando o jogo. Na primeira vez leva alguns minutos..."
if ! make -j"$(nproc)" > build.log 2>&1; then
    tail -30 build.log
    echo "A compilacao falhou. O registro completo esta em build.log"
    exit 1
fi
exec python3 tools/saga/web/serve.py pokesaga.gba
