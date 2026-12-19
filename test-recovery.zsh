#!/bin/zsh -f
# Only disposable child processes in an isolated fixture. Takes about 75 seconds.
set -eu
cd "$(dirname "$0")"
D=$(mktemp -d /private/tmp/MQRecovery.XXXXXXXX)
export CLANG_MODULE_CACHE_PATH="$D/modules"
xcrun --sdk macosx clang Fixture17.c -o "$D/fixture"
xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -fblocks -framework AppKit -framework Foundation -framework ServiceManagement RecoveryTests.m -o "$D/check"
"$D/check" "$D/fixture" "$D/fixture"
