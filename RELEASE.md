# MacQueue 4.1 Public Beta

**Is MacQueue actually connected?** Click the pairing count on the menu bar panel to open **Setup & health**. New users can select apps, preview decisions and verify a local command before enabling scheduling.

- **Setup** suggests Responsive on Macs with up to 16 GB of memory and Balanced above that. Keeping your current policy is always an option.
- **Health checks** flag missing or changed hooks, stale samples and an incomplete exit record. The app checks again on wake. A missing exit record alone cannot establish a crash. Quitting from the menu leaves the app closed.
- **Replay** filters brief background wakes. With no visible work, pressure present at the first sample needs to persist for a minute before it creates a replay. Queued or active work can qualify sooner. Manual flags stay immediate. Existing replays age out normally.

**Upgrade** on macOS 13 or later. Let the queue drain, quit MacQueue, run the package under the same user account and reopen MacQueue with Spotlight. Check any approval required by your clients. Existing settings and configured private sync carry over. Fresh installs have no reporting destination. New health records stay local.

MacQueue controls supported local tool starts. Running processes still use memory and macOS can still suspend apps. This beta installer has no Developer ID signature or Apple notarization. macOS may block it. See the [build instructions](BUILD.md), [user guide](GUIDE.md) and [MIT license](LICENSE).

## 中文

首次使用可在「接入与检查」选择应用，先观察一次本地命令，确认收到前后回调后再开启调度。16 GB 及以下建议流畅优先，更大内存建议平衡。策略由你决定。

- 点击主面板右上角，检查钩子、采样和上次退出状态。唤醒后自动复查。上次没有完整退出记录不一定代表崩溃。菜单退出后应用会保持关闭。
- 减少短暂后台唤醒占用回放名额。首次采样已高压且没有任务活动时，持续一分钟并取得有效样本后再自动记录。排队或运行中的任务可提前触发。录制时手动标记仍即时生效。

升级请等队列清空，退出旧版，在同一账户安装后用 Spotlight 打开。保留原设置和已配置的私有同步。新安装无上报地址，检查记录仅保存在本机。安装包未经 Developer ID 签名和 Apple 公证，系统可能拦截。
