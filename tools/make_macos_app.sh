#!/bin/sh
# Build an Apple Silicon app and ZIP after tools/decompile.py generates src/.
# Requires Xcode 26 or newer and Homebrew's cmake and sdl2-compat.
# license:BSD-3-Clause
set -eu
cd "$(dirname "$0")/.."

fail() { printf '%s\n' "$*" >&2; exit 1; }

[ "$(uname -s)" = Darwin ] && [ "$(uname -m)" = arm64 ] || fail "Run this on an Apple Silicon Mac."
command -v brew >/dev/null && command -v cmake >/dev/null || fail "Install Homebrew, then run: brew install cmake sdl2-compat"
xcrun --find actool >/dev/null || fail "Select Xcode 26 or newer to compile the Icon Composer artwork."
icon_name=ddonpach-mac
icon_source="$PWD/ports/sdl2/icon/$icon_name.icon"
[ -f "$icon_source/icon.json" ] || fail "Missing Icon Composer source: $icon_source"
sdl2_prefix=$(brew --prefix sdl2-compat)
sdl3_prefix=$(brew --prefix sdl3)
sdl2="$sdl2_prefix/lib/libSDL2-2.0.0.dylib"
sdl3="$sdl3_prefix/lib/libSDL3.dylib"
[ -f "$sdl2" ] && [ -f "$sdl3" ] || fail "Install the SDL libraries with: brew install sdl2-compat"

version=$(sed -nE 's/^project\(ddonpach[[:space:]]+VERSION[[:space:]]+([0-9]+\.[0-9]+\.[0-9]+).*/\1/p' CMakeLists.txt)
[ -n "$version" ] || fail "Couldn't read the project version from CMakeLists.txt."
name="DoDonPachi-$version-macos-arm64"
build_dir="$PWD/build/macos-arm64-app"
output="$build_dir/$name"
archive="$PWD/release/$name.zip"

cmake -S . -B "$build_dir" \
    -DCMAKE_BUILD_TYPE=Release \
    -DCMAKE_OSX_ARCHITECTURES=arm64 \
    -DSDL2_DIR="$sdl2_prefix/lib/cmake/SDL2" \
    -DDDONPACH_BIN_DIR="$build_dir/bin"
cmake --build "$build_dir" --config Release --parallel --target ddonpach

stage=$(mktemp -d "$build_dir/.package.XXXXXX")
cleanup() {
    if [ -e "$stage/previous.app" ] && [ ! -e "$output/DoDonPachi.app" ]; then
        mv "$stage/previous.app" "$output/DoDonPachi.app" || return
    fi
    rm -rf "$stage"
}
trap cleanup 0
trap 'exit 1' HUP INT TERM
package="$stage/$name"
app="$package/DoDonPachi.app"
program="$app/Contents/MacOS/ddonpach"
frameworks="$app/Contents/Frameworks"
resources="$app/Contents/Resources"
mkdir -p "$(dirname "$program")" "$frameworks" "$resources" "$package/licenses"

cp "$build_dir/bin/ddonpach" "$program"
cp -L "$sdl2" "$frameworks/libSDL2-2.0.0.dylib"
# sdl2-compat loads libSDL3.dylib dynamically from its own directory.
cp -L "$sdl3" "$frameworks/libSDL3.dylib"
sdl2_id=$(otool -D "$sdl2" | sed -n '2p')
install_name_tool -change "$sdl2_id" '@executable_path/../Frameworks/libSDL2-2.0.0.dylib' "$program"
for library in "$frameworks"/*.dylib; do
    install_name_tool -id "@rpath/${library##*/}" "$library"
    codesign --force --sign - "$library"
done

cp ports/sdl2/release/gamecontrollerdb.txt "$resources/"

# The newest minimum OS version among the executable and its two libraries.
minimum_os=$(otool -l "$program" "$frameworks"/*.dylib | awk '
    $1 == "minos" || $1 == "version" && legacy {
        split($2, parts, ".")
        version = parts[1] * 1000000 + parts[2] * 1000 + parts[3]
        if (version > newest) {
            newest = version
            minimum = $2
        }
    }
    $1 == "cmd" { legacy = $2 == "LC_VERSION_MIN_MACOSX" }
    END { print minimum }
')
[ -n "$minimum_os" ] || fail "Couldn't determine the app's minimum macOS version."
xcrun actool "$icon_source" --compile "$resources" --platform macosx \
    --minimum-deployment-target "$minimum_os" --target-device mac --app-icon "$icon_name" \
    --output-partial-info-plist "$stage/icon-info.plist" --output-format human-readable-text
icon_file=$(plutil -extract CFBundleIconFile raw "$stage/icon-info.plist")
icon_name=$(plutil -extract CFBundleIconName raw "$stage/icon-info.plist")
[ -s "$resources/Assets.car" ] && [ -s "$resources/$icon_file.icns" ] || fail "Xcode didn't produce the app icon resources."
cat >"$app/Contents/Info.plist" <<EOF
<?xml version="1.0" encoding="UTF-8"?>
<!DOCTYPE plist PUBLIC "-//Apple//DTD PLIST 1.0//EN" "https://www.apple.com/DTDs/PropertyList-1.0.dtd">
<plist version="1.0">
<dict>
    <key>CFBundleExecutable</key>
    <string>ddonpach</string>
    <key>CFBundleIconFile</key>
    <string>$icon_file</string>
    <key>CFBundleIconName</key>
    <string>$icon_name</string>
    <key>CFBundleIdentifier</key>
    <string>org.ddonpach.recomp</string>
    <key>CFBundleName</key>
    <string>DoDonPachi</string>
    <key>CFBundlePackageType</key>
    <string>APPL</string>
    <key>CFBundleShortVersionString</key>
    <string>$version</string>
    <key>CFBundleVersion</key>
    <string>$version</string>
    <key>LSMinimumSystemVersion</key>
    <string>$minimum_os</string>
</dict>
</plist>
EOF
plutil -lint "$app/Contents/Info.plist"
codesign --force --sign - "$app"
codesign --verify --deep --strict "$app"

cp CHANGELOG.md "$package/CHANGES.txt"
cp LICENSE "$package/licenses/DoDonPachi-Recomp.txt"
cp runtime/LICENSE "$package/licenses/Cave68kSDK.txt"
cp runtime/LICENSE.tmnt-runtime "$package/licenses/tmntarcade-runtime.txt"
cp runtime/port/fonts/OFL-ChakraPetch.txt "$package/licenses/ChakraPetch-OFL.txt"
cp ports/sdl2/release/gamecontrollerdb-LICENSE.txt "$package/licenses/gamecontrollerdb.txt"
cp "$sdl2_prefix/LICENSE.txt" "$package/licenses/SDL2-compat.txt"
cp "$sdl3_prefix/LICENSE.txt" "$package/licenses/SDL3.txt"
sed -e 's/(ddonpach.exe)/(DoDonPachi.app)/' \
    -e 's/SDL2.dll, Simple DirectMedia Layer: see SDL2.txt/SDL2 compatibility layer and SDL3: see SDL2-compat.txt and SDL3.txt/' \
    ports/sdl2/release/NOTICES.txt >"$package/licenses/NOTICES.txt"
cat >"$package/README.txt" <<EOF
DoDonPachi Recomp $version for Apple Silicon (macOS $minimum_os or newer)

Open DoDonPachi.app. On first launch, drag your own ddonpach.zip onto the
game's ROM selection window. The game saves its data and settings in
~/Library/Application Support/DoDonPachi. The ZIP includes no ROM files.

This app is ad hoc signed for local testing. Controls and other settings:
https://github.com/CapsLock4284/DoDonPachi-Recomp#playing
EOF

# Archive only the fresh package.
ditto -c -k --keepParent "$package" "$stage/$name.zip"
mkdir -p "$output" release
cp "$package/README.txt" "$package/CHANGES.txt" "$output/"
ditto "$package/licenses" "$output/licenses"
if [ -e "$output/DoDonPachi.app" ]; then
    mv "$output/DoDonPachi.app" "$stage/previous.app"
fi
mv "$app" "$output/"
mv -f "$stage/$name.zip" "$archive"
printf '\nApp: %s\nZIP: %s\n' "$output/DoDonPachi.app" "$archive"
