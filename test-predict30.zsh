#!/bin/zsh -f
# Disposable home. Four sequential Python workers, one at a time.
set -eu
cd "$(dirname "$0")"
D=$(mktemp -d /private/tmp/MQ30AG.XXXXXXXX)
export CLANG_MODULE_CACHE_PATH="$D/modules"
xcrun --sdk macosx clang Antigravity30.c -o "$D/agy"
xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -framework AppKit -framework Foundation -framework ServiceManagement PredictionTests.m -o "$D/check"
HOME="$D" /usr/bin/perl -f Agent.pl attach google
printf '%s\n' 'import time' 'a=bytearray(392*1024*1024)' 'time.sleep(2.5)' > "$D/process_data.py"
"$D/check" "$D"
