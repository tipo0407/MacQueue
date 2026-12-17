# MacQueue

**Keep light tasks moving while builds wait for memory.** MacQueue lives in the macOS menu bar and coordinates local tool calls from Claude Code, Codex and Antigravity.

[**Download MacQueue 1.4 Beta for Mac**](https://github.com/tipo0407/MacQueue/raw/cd67d43e2edd63a77fb9b973daac823fcc1bdde9/downloads/MacQueue-1.4-Beta.pkg)　·　[Release notes](https://github.com/tipo0407/MacQueue/releases/tag/v1.4.0-beta.1)　·　[SHA-256](SHA256SUMS.txt)　·　[中文说明](#中文升级说明)

macOS 13 or later · Apple silicon and Intel · English by default · 简体中文可切换

> This beta has an ad hoc app signature. The installer does not have a Developer ID signature or Apple notarization. macOS may block it. Verify the source and review [Apple’s guidance](https://support.apple.com/102445) before installing.

<img src="preview.png" width="355" alt="MacQueue shows high memory pressure, three detected apps and the Enable scheduling button.">

## Get started

1. **Upgrading?** Let the queue empty, quit MacQueue and keep your app data. Install with the same macOS account. No need to uninstall the previous version.
2. Double-click the downloaded **.pkg**. Use Spotlight to open MacQueue and click **MQ** in the menu bar.
3. On a new Mac, review the detected apps and choose **Enable scheduling**. MacQueue backs up existing settings before adding local hooks. For Codex, review the new entries in Settings → Hooks. Start a new session.
4. Keep **Auto** selected. Open **Details** to inspect local estimates. Click **中文** at the bottom to switch languages.

## What gets queued

Recognized heavy commands wait under elevated memory pressure. Light calls such as reading files usually pass through. After roughly 15 seconds of normal pressure, waiting jobs can resume in order. Auto starts with one heavy task. With enough headroom and at least three stable solo samples in each relevant category, two may run together.

Only supported local hook events can be scheduled. MacQueue cannot cap RAM, stop tasks already running, resume a suspended app or prevent every memory warning. A request can wait up to eight minutes. A client may cancel sooner. Avoid using two schedulers on the same hooks.

## Privacy and upgrades

Fresh installs keep statistics on this Mac. No sign-up, deploy key or cloud storage is needed for scheduling. Optional report sync uses your own iCloud Drive or a dedicated private GitHub repository. Learning stays local. A paired 1.3 installation reuses the existing device key and recovers its profile from its original private repository. An offline Mac retries later. Keep the device’s data folder and original authorization intact.

To remove MacQueue, wait for the queue to empty, turn off each app, sync and login switches, then quit and remove the app. See **Help** for details. This repository distributes the installer and documentation. Use the **.pkg** download link above to install. The automatic source archives are unnecessary.

## 中文升级说明

[下载 MacQueue 1.4 Beta 安装包](https://github.com/tipo0407/MacQueue/raw/cd67d43e2edd63a77fb9b973daac823fcc1bdde9/downloads/MacQueue-1.4-Beta.pkg)。等队列清空，退出旧版，用原 macOS 账户双击安装包覆盖安装。无需卸载，也不要删除应用数据。安装完成后，按 ⌘ 空格打开 MacQueue，点菜单栏 **MQ → 中文**。

1.3 已启用同步且原授权有效的设备会沿用配置和本机密钥。点 **Sync → Sync now** 可检查同步。全新安装默认只在本机运行。此测试版尚未获得 Apple 开发者签名和公证，系统可能会阻止安装。
