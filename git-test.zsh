#!/bin/zsh -f
set -eu
T=$(mktemp -d /private/tmp/MQGitBuild.XXXXXXXX)
cd "$(dirname "$0")"
export CLANG_MODULE_CACHE_PATH="$T/modules" GIT_CONFIG_GLOBAL=/dev/null GIT_CONFIG_NOSYSTEM=1
xcrun --sdk macosx clang -Wno-deprecated-declarations -fobjc-arc -fblocks -framework AppKit -framework Foundation -framework ServiceManagement GitTests.m -o "$T/gittest"
D=$(mktemp -d "$T/local.XXXXXX")
git -c init.defaultBranch=main init -q --template= "$D/seed"
printf '# Test report storage' > "$D/seed/README.md"
git -C "$D/seed" add README.md
git -C "$D/seed" -c user.name=Test -c user.email=test@localhost.invalid commit -qm Init
git clone -q --bare "$D/seed" "$D/remote.git"
git -C "$D/seed" checkout -qb macqueue-sync-v1
printf '%s' '{"id":"1234","readme":"2df280345c7524e22c9ad59022a62960b4ffc5b0","repository":"example/reports"}' > "$D/seed/profile.json"
git -C "$D/seed" add profile.json
git -C "$D/seed" -c user.name=QA -c user.email=qa@localhost.invalid commit -qm Migration
git -C "$D/seed" push -q "$D/remote.git" macqueue-sync-v1
"$T/gittest" "$D/remote.git"
