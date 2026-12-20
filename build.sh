#!/bin/zsh -f
# Build with Apple's Command Line Tools on macOS 13 or later.
set -eu
cd "$(dirname "$0")"
out="${MQ_OUTPUT:-$PWD/build}/MacQueue.app"
mkdir -p "$out/Contents/MacOS" "$out/Contents/Resources"
xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -O2 -arch arm64 -arch x86_64 -mmacosx-version-min=13.0 \
  -framework Foundation -framework AppKit -framework ServiceManagement MacQueue.m -o "$out/Contents/MacOS/MacQueue"
cp Info.plist "$out/Contents/"
cp Agent.pl MacQueue.icns "$out/Contents/Resources/"
cp Installer/License.html Privacy.html Disclaimer.html LICENSE ADAPTERS.md help.html help-zh.html "$out/Contents/Resources/"
if [[ -n "${MQ_APP_IDENTITY:-}" ]]; then
  [[ "$MQ_APP_IDENTITY" == "Developer ID Application: "* ]] || exit 3
  codesign --force --options runtime --sign "$MQ_APP_IDENTITY" --timestamp "$out"
else
  codesign --force --options runtime --sign - --timestamp=none "$out"
fi
codesign --verify --strict --all-architectures "$out"
echo "$out"
