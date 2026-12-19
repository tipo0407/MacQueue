#!/bin/zsh -f
set -euo pipefail
cd "$(dirname "$0")"
D=$(mktemp -d /private/tmp/MQRelaunch.XXXXXXXX)
export CLANG_MODULE_CACHE_PATH="$D/modules"
B="$D/Sample.app/Contents"
mkdir -p "$B/MacOS"
cp Agent.pl "$D"
cp Info.plist "$B/"
plutil -replace CFBundleIdentifier -string local.macqueue.test.restart19b "$B/Info.plist"
plutil -replace CFBundleName -string MQFixture19 "$B/Info.plist"
plutil -replace CFBundleDisplayName -string MQFixture19 "$B/Info.plist"
plutil -replace CFBundleExecutable -string MQFixture19 "$B/Info.plist"
for pair in "Fixture19.m|$B/MacOS/MQFixture19" "RestartTests.m|$D/restart"; do
    xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -fblocks -framework AppKit -framework Foundation -framework ServiceManagement "${pair%|*}" -o "${pair#*|}"
done
codesign --force --sign - --timestamp=none "$D/Sample.app"
"$D/restart" "$D"
