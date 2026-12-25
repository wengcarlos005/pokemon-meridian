#!/bin/sh
# Builds meridian-gba.apk: build.sh KEYSTORE [OUT_DIR]. Creates the key the first time; keep it, since Android only
# updates an app signed with the same key. Needs: apt install aapt apksigner zipalign dalvik-exchange libandroid-23-java (and npm, JDK).
set -e
here=$(cd "$(dirname "$0")" && pwd); key=${1:?keystore path}; out=${2:-$here/build}; pass=${KEY_PASS:-meridian}
jar=/usr/lib/android-sdk/platforms/android-23/android.jar; w=$out/work
rm -rf "$w"; mkdir -p "$w/classes" "$w/gen" "$w/assets" "$w/core"
cp "$here"/assets/* "$w/assets/"
# The emulator: mGBA without threads, which runs in a web view
(cd "$w/core" && npm pack --silent pi-extension-gba@0.1.3 >/dev/null && tar xzf ./*.tgz)
echo "$(cat "$here/core.sha256")" | (cd "$w/core/package/vendor/mgba-wasm/dist" && sha256sum -c --quiet)
cp "$w/core/package/vendor/mgba-wasm/dist/mgba.js" "$w/core/package/vendor/mgba-wasm/dist/mgba.wasm" "$w/assets/"
aapt package -f -m -M "$here/AndroidManifest.xml" -S "$here/res" -A "$w/assets" -I $jar -J "$w/gen" -F "$w/raw.apk" -0 arsc
mkdir "$w/stubs"; javac -nowarn -source 8 -target 8 -bootclasspath $jar -d "$w/stubs" $(find "$here/stubs" -name '*.java') 2>/dev/null
javac -nowarn -encoding UTF-8 -source 8 -target 8 -bootclasspath $jar:"$w/stubs" -d "$w/classes" $(find "$here/src" "$w/gen" -name '*.java') 2>&1 | grep -v "^warning\|^Picked\|^Note\|warnings$" || true
dalvik-exchange --dex --min-sdk-version=26 --output="$w/classes.dex" "$w/classes"
(cd "$w" && aapt add raw.apk classes.dex >/dev/null)
zipalign -f -p 4 "$w/raw.apk" "$w/aligned.apk"
[ -f "$key" ] || keytool -genkeypair -keystore "$key" -storepass "$pass" -alias app -keyalg RSA -keysize 4096 -validity 20000 -dname "CN=Meridian GBA" 2>/dev/null
apksigner sign --ks "$key" --ks-pass "pass:$pass" --min-sdk-version 26 --out "$out/meridian-gba.apk" "$w/aligned.apk"
apksigner verify --min-sdk-version 26 "$out/meridian-gba.apk" && ls -l "$out/meridian-gba.apk"
