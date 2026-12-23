#!/bin/zsh -f
set -eu
cd "$(dirname "$0")"
D=$(mktemp -d /private/tmp/MQChecks.XXXXXXXX)
export CLANG_MODULE_CACHE_PATH="$D/modules"
for name in UpdateTests HealthTests ReviewTests TaskTests ResourcesTests TrendTests LearningTests AdmissionTests QualityTests HistoryTests; do
  xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -fblocks -framework AppKit -framework Foundation -framework ServiceManagement "$name.m" -o "$D/$name"
  "$D/$name"
done
/bin/zsh git-test.zsh
node BridgeTests.cjs
node LifecycleTests.cjs
node test.cjs
node LongWaitTests.cjs
