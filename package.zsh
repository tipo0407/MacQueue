#!/bin/zsh -f
# Local build by default. A release build requires both Developer ID identities.
set -euo pipefail
cd "$(dirname "$0")"
kind="${1:-local}"
[[ "$kind" == local || "$kind" == notarize ]] || { echo "Usage: zsh package.zsh [local|notarize]"; exit 2; }
output="${MQ_DIST:-$PWD/dist}"
mkdir -p "$output"
output=$(cd "$output" && pwd)
D=$(mktemp -d /private/tmp/MQPackage.XXXXXXXX)
mkdir -p "$D/components" "$D/payload"
export MQ_OUTPUT="$D/payload" CLANG_MODULE_CACHE_PATH="$D/modules" COPYFILE_DISABLE=1
signing=()
if [[ "$kind" == notarize ]]; then
  : "${MQ_APP_IDENTITY:?Developer ID Application identity required}"
  : "${MQ_INSTALLER_IDENTITY:?Developer ID Installer identity required}"
  : "${MQ_NOTARY_PROFILE:?notarytool Keychain profile required}"
  [[ "$MQ_INSTALLER_IDENTITY" == "Developer ID Installer: "* ]] || exit 3
  signing=(--sign "$MQ_INSTALLER_IDENTITY" --timestamp)
  filename=MacQueue-4.0-macOS.pkg
else
  unset MQ_APP_IDENTITY
  filename=MacQueue-4.0-Public-Beta.pkg
fi
/bin/zsh build.sh
pkgbuild --analyze --root "$D/payload" "$D/components.plist"
for key in BundleHasStrictIdentifier BundleIsVersionChecked; do
  plutil -replace "0.$key" -bool YES "$D/components.plist"
done
plutil -replace 0.BundleIsRelocatable -bool NO "$D/components.plist"
pkgbuild --root "$D/payload" --component-plist "$D/components.plist" --identifier local.macqueue.menubar.package --version 4.0 --install-location /Applications --ownership recommended "$D/components/MacQueueCore.pkg"
productbuild --distribution Package.xml --package-path "$D/components" --resources Installer "${signing[@]}" "$D/$filename"
if [[ "$kind" == notarize ]]; then
  xcrun notarytool submit "$D/$filename" --keychain-profile "$MQ_NOTARY_PROFILE" --wait --output-format json > "$D/notary.json"
  [[ "$(plutil -extract status raw "$D/notary.json")" == Accepted ]] || { echo "Not accepted. See $D/notary.json"; exit 4; }
  xcrun stapler staple "$D/$filename"
  xcrun stapler validate "$D/$filename"
  spctl --assess --type install --verbose "$D/$filename"
fi
pkgutil --expand-full "$D/$filename" "$D/check"
codesign --verify --deep --strict --all-architectures "$D/check/MacQueueCore.pkg/Payload/MacQueue.app"
diff -rq "$D/payload/MacQueue.app" "$D/check/MacQueueCore.pkg/Payload/MacQueue.app"
cp "$D/$filename" "$output/$filename"
(cd "$output" && shasum -a 256 "$filename")
echo "Verified payload in $D"
