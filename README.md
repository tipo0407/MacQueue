# MacQueue

**Let Claude Code, Codex and Antigravity share a Mac without starting every heavy task at once.**

MacQueue is an open-source macOS menu bar app. It learns the memory peaks of repeated local commands, previews which calls would wait, and can queue supported work until CPU and memory pressure ease.

[**Download 4.0 Public Beta · macOS installer**](https://github.com/tipo0407/MacQueue/releases/download/v4.0.0-beta.1/MacQueue-4.0-Public-Beta.pkg)　·　[Releases](https://github.com/tipo0407/MacQueue/releases)　·　[SHA-256](SHA256SUMS.txt)　·　[中文](#中文)

macOS 13+　·　Apple silicon & Intel　·　English & 简体中文　·　[MIT](LICENSE)　·　No account required

<img src="preview.png" width="338" alt="Shadow Mode preview for three integrated apps"> <img src="about.png" width="338" alt="Optional update checks, public feedback and privacy settings">

*Example readings. Daily update checks are off on a fresh install.*

## What made my Mac slow?

Open **MQ → Review & policy**. Move the slider across a pressure event to compare CPU, memory and queued work. A high app baseline calls for a different response than several builds starting together. If a task cannot be identified reliably, MacQueue says so.

<img src="replay.png" width="650" alt="Example pressure replay with a memory warning and overlapping tasks">

*Illustrative data. Replay and matched comparisons stay on this Mac.*

| Page | What you can do |
|---|---|
| Replay | Inspect up to one minute before a warning and two minutes afterwards. Flag lag manually. |
| Outcomes | Check resolved waits, timeouts and questionable forecasts. Compare similar starting loads across Shadow Mode and Scheduling. Open the full seven-day report here. |
| Policy | Choose a profile for Auto, protect foreground calls or editing work, and set a 30-minute timer. |
| Adapters | Allow a cooperative client to join the same queue with the [v1 adapter protocol](ADAPTERS.md). |

[Release notes](RELEASE.md) · [User guide](GUIDE.md) · [Privacy](PRIVACY.md) · [Contributing](CONTRIBUTING.md)

## Start with a preview

1. **Install.** Let any existing queue drain, quit MacQueue and double-click the package under the same macOS account. Open MacQueue with Spotlight. This beta has no Developer ID installer signature or Apple notarization. macOS may block it. See [Apple’s guidance](https://support.apple.com/102445) or [build locally](BUILD.md).
2. **Connect.** Click **MQ → Settings** to connect individual clients. Review hook changes in Codex, save work and reopen clients as needed. Run a local command in a new session. A filled circle confirms a recent pair of callbacks.
3. **Observe.** Turn on Resources, Task tracking, Local stats and Task predictions. Leave Scheduling off. In **Tasks & resources → Tasks**, compare arrival estimates and sampled peaks. Select **Accuracy** for coverage and mistakes.
4. **Schedule.** Turn on Scheduling when ready. Light requests normally pass through. Eligible heavy calls can wait and resume as pressure eases. Keep the app and client session running.
5. **Review.** Look under **Inside apps** after five continuous minutes. Compare persistent app components with Python and other workers, then check the **7-day report** for trends.

MacQueue acts at supported local tool calls. It cannot set a hard RAM limit, guarantee that macOS will never stall, or revive a suspended app. Process attribution and forecasts can be wrong. [Read the full guide](GUIDE.md) and [beta limitations](DISCLAIMER.md).

## What stays on your Mac

| Feature | Behavior |
|---|---|
| Local learning | Each Mac learns independently. No usage analytics or automatic diagnostics go to maintainers. |
| Update checks | Off by default. **Settings → About** can read a public GitHub checksum file once or daily. You choose whether to download and install. |
| Feedback | Opens a GitHub draft after confirmation. No attachments or automatic submission. Submitted issues are public. |
| Upgrades | A fresh installation has no reporting destination. Previously configured devices can manage their existing private sync. See [Privacy](PRIVACY.md). |

## Build and contribute

Apple Command Line Tools are required. Node.js and Python 3 are used by the tests.

```sh
git clone https://github.com/tipo0407/MacQueue.git
cd MacQueue
zsh build.sh
zsh test.zsh
```

The app builds into `build/MacQueue.app`. A local development build shares configuration with the installed app. Read the [build guide](BUILD.md) before launching it.

- Start with [MacQueue.m](MacQueue.m) for the menu, [Agent.pl](Agent.pl) for client hooks, [Predict30.h](Predict30.h) for local predictions, [Audit31.h](Audit31.h) and [Baseline31.h](Baseline31.h) for diagnostics, or [Updates32.h](Updates32.h) to inspect the updater.
- [Report a bug](https://github.com/tipo0407/MacQueue/issues/new?template=bug_report.md) · [Suggest a feature](https://github.com/tipo0407/MacQueue/issues/new?template=feature_request.md) · [Contribute](CONTRIBUTING.md) · [Security concerns](SECURITY.md)
- Use synthetic examples. Never post logs, reports, secrets, personal paths, private project details or unredacted screenshots.

Source and documentation are available under the [MIT License](LICENSE). MacQueue is an independent project.

## 中文

**MacQueue 是一款开源的 macOS 菜单栏工具，协调 Claude Code、Codex 和 Antigravity 的本地重任务。** 可先在影子模式观察预测，确认效果后再开启自动调度。

[**下载 4.0 公开测试版**](https://github.com/tipo0407/MacQueue/releases/download/v4.0.0-beta.1/MacQueue-4.0-Public-Beta.pkg)　·　[使用手册](GUIDE.md#中文升级说明)　·　[隐私政策](PRIVACY.md)　·　[免责声明](DISCLAIMER.md)　·　[参与贡献](CONTRIBUTING.md)

<img src="preview-zh.png" width="338" alt="影子模式示例读数"> <img src="about-zh.png" width="338" alt="更新、反馈与隐私入口">

<img src="replay-zh.png" width="650" alt="压力回放示例">

**MQ → 回放与策略** 可以回看告警前后的 CPU、内存和队列，标记卡顿，查看调度效果及完整七天报告，设置流畅优先、平衡或效率优先。支持前台保护和 30 分钟专注计时。社区客户端可按 [本机接入协议](ADAPTERS.md) 共享队列。回放数据仅保存在本机。

*界面使用示例数据。系统要求为 macOS 13 或以上，支持 Apple 芯片和 Intel。*

1. 升级前先等队列清空，退出旧版，用原账户安装。打开 MacQueue，点菜单栏 MQ → 中文。此测试版未经 Developer ID 签名和 Apple 公证，macOS 可能拦截。也可以从源码构建。
2. 在设置中接入客户端。在 Codex 中检查工具回调，保存工作后按需重启客户端。在新会话运行本地命令，实心圆表示近期有配对回调。
3. 在「任务与资源 → 任务 → 预测统计」查看覆盖、误判和漏判。「应用内部」在连续五分钟后显示常驻下限。采样结果不能证明内存泄漏。
4. 新安装默认离线，无需账号，不向维护者自动上传报告。已配置的私有同步保留。到「设置 → 关于」可选择每天检查更新，安装由你决定。反馈会打开公开议题草稿，无自动附件，请勿提交个人信息。
5. 欢迎贡献。代码采用 MIT 许可，可修改、商用和分发，须按许可证保留版权与许可声明。
