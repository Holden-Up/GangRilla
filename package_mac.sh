#!/bin/bash
# Builds GangRilla.app for macOS, signs it locally and zips it as out/GangRilla-mac.zip.
# Needs Apple's command line tools and CMake. Run on a Mac, from Terminal:   bash package_mac.sh
set -euo pipefail
cd "$(dirname "$0")"

fail() {
	echo >&2
	echo "Packaging failed: $1" >&2
	exit 1
}
trap 'echo >&2; echo "Packaging failed (see the error above)." >&2' ERR

[ "$(uname -s)" = "Darwin" ] || fail "this script only runs on macOS."
xcode-select -p >/dev/null 2>&1 || fail "Apple's command line tools are missing."
command -v cmake >/dev/null 2>&1 || fail "CMake is missing, or not on your PATH."

NAME=GangRilla
BUILD=out/build/mac
DIST=out/dist/mac
APP="$DIST/$NAME.app"
ZIP="out/$NAME-mac.zip"

# One version number for both platforms.
VERSION=$(sed -n 's/.*VALUE "ProductVersion", "\([0-9.]*\)".*/\1/p' windows/gangrilla.rc)
[ -n "$VERSION" ] || fail "no version found in windows/gangrilla.rc"

# One app for both Apple Silicon and Intel Macs.
cmake -S . -B "$BUILD" -DCMAKE_BUILD_TYPE=Release -DSHIP_GAME=ON \
	"-DCMAKE_OSX_ARCHITECTURES=arm64;x86_64" -DCMAKE_OSX_DEPLOYMENT_TARGET=10.15
cmake --build "$BUILD" --parallel "$(sysctl -n hw.ncpu)"

rm -rf "$APP" "$ZIP"
mkdir -p "$APP/Contents/MacOS" "$APP/Contents/Resources"
cp "$BUILD/mygame" "$APP/Contents/MacOS/$NAME"
cp -R resources "$APP/Contents/Resources/resources"
cp macos/gangrilla.icns "$APP/Contents/Resources/"
sed "s/@VERSION@/$VERSION/g" macos/Info.plist > "$APP/Contents/Info.plist"

# Downloaded files can carry attributes that codesign rejects.
find "$APP" -name .DS_Store -delete
xattr -cr "$APP"

# A local ("ad-hoc") signature: free, but macOS still warns the first time the app is opened.
codesign --force --sign - "$APP"
codesign --verify --strict "$APP"

# ditto keeps permissions and the signature intact.
ditto -c -k --keepParent "$APP" "$ZIP"

echo
echo "Done: $(pwd)/$ZIP   (version $VERSION)"
