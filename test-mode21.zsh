#!/bin/zsh -f
set -eu
cd "$(dirname "$0")"
D=$(mktemp -d /private/tmp/MQTestAG21.XXXXXXXX)
export CLANG_MODULE_CACHE_PATH="$D/modules"
xcrun --sdk macosx clang Antigravity21.c -o "$D/agy"
xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -framework AppKit -framework Foundation -framework ServiceManagement ModeTests.m -o "$D/check"
HOME="$D" /usr/bin/perl -f Agent.pl attach google
"$D/check" "$D"
