# MacQueue

Keep heavy local builds in order across Claude Code, Codex and Antigravity. See what’s waiting and how long it has waited. When CPU and memory recover, eligible calls continue in their original sessions.

[**Download MacQueue 1.6 Beta for macOS**](https://github.com/tipo0407/MacQueue/raw/bb9164e4c689776c4d93c4dfbc8f5eb64672d503/downloads/MacQueue-1.6-Beta.pkg)　·　[SHA-256](SHA256SUMS.txt)　·　[中文升级说明](#中文升级说明)

macOS 13+ · Apple silicon and Intel · English by default · 简体中文

> This beta has an ad hoc app signature. The installer has no Developer ID signature or Apple notarization. macOS may block it. Verify the source and review [Apple’s guidance](https://support.apple.com/102445).

<img src="preview.png" width="360" alt="MacQueue 1.6 shows queue status, resource readings and connected clients.">

## Install or upgrade

1. Wait for the old queue to empty. Quit MacQueue, keep your existing data, and double-click the .pkg under the same macOS account.
2. Press ⌘ Space, open MacQueue and click **MQ**. On a fresh install choose **Enable scheduling** and review any client prompts.
3. **Claude Code and Antigravity** · At launch, MacQueue backs up and extends its standard 540-second hooks. Save work and restart the clients so they read the new timeouts. Custom limits and disabled integrations are preserved.
4. **Codex** · An existing connection keeps its original eight-minute wait to preserve the approved hook. When idle, choose **MQ → Settings → Extend Codex**. Review the changed hook in **Codex Settings → Hooks**, then start a new conversation. New installs can go straight to the hook review.
5. Open **7-day report** to check how many requests waited eight minutes or longer, how many resumed, and what was limiting the Mac at timeout. The latest reports include a breakdown by client. Older versions lack reason counters.

## How waiting works

- Lightweight operations usually pass through. Supported heavy commands, such as builds or test suites, wait at the client's pre-tool hook. MacQueue holds the original request. It never saves commands for later execution or silently replays cancelled jobs.
- A standard 1.6 request can wait up to **four hours**. Its client hook is configured for four hours and two minutes to leave a response margin. Earlier client limits still apply. Keep the session and MacQueue open. A timeout, restart, disconnection or cancellation can end a request. Expired calls from prior versions cannot be recovered.
- No new heavy work starts through the managed queue during warning or critical memory pressure. Allow about 15 seconds of normal pressure. Sustained CPU saturation also holds work. CPU recovery takes eight seconds at or below 75%. Long-waiting builds resume in arrival order, one at a time. A fresh warning pauses further releases. Missing completion signals can occupy a slot for up to 30 minutes.
- Auto starts with one heavy slot and can allow two after stable solo samples and budget checks. Additional light-agent capacity is an estimate. The process review is read-only. MacQueue does not cap RAM, stop a running command, wake an app suspended by macOS or control remote inference. Use only one scheduler per hook.
- Turning scheduling off or quitting hands waiting calls back to their clients. Check the queue before making changes.

## Privacy

Fresh installs are local. Optional aggregate reports include resource statistics, wait counts, release counts and timeout categories. Raw commands, code, conversations, process names, PIDs, project paths and learning profiles are excluded. Existing iCloud and authorized private GitHub settings carry over. Use **Settings → Sync** to check status.

This public repository distributes installers and documentation. To uninstall, let the queue drain, disconnect the clients, disable sync and login, then quit and remove MacQueue. See Help for data locations.

## 中文升级说明

[下载 MacQueue 1.6 Beta 安装包](https://github.com/tipo0407/MacQueue/raw/bb9164e4c689776c4d93c4dfbc8f5eb64672d503/downloads/MacQueue-1.6-Beta.pkg)。等旧队列清空并退出 MacQueue，使用同一账户安装。请保留本机数据与原有密钥。通过 Spotlight 打开 MacQueue，点击菜单栏 **MQ → 中文**。

- **Antigravity、Claude Code** 的标准旧钩子会自动备份并延长。保存工作后重启这两个客户端，使新配置生效。
- **旧版 Codex** 保留原来的 8 分钟上限，以免现有授权失效。在空闲时点击 **设置 → 延长 Codex 等待**，再到 Codex 设置 → Hooks 审核并开启新会话。
- 标准新配置在原会话内最长等待 4 小时。系统压力消退后自动按序放行，客户端可能更早结束。已取消、已超时或已断开的请求不会重放。请保持客户端和 MacQueue 运行。
- 点击 **近 7 天报告** 查看长等待放行、超时与断开记录。原有同步配置保留。此测试版未经 Developer ID 签名或 Apple 公证，macOS 可能拦截安装。

[Previous 1.5 Beta](https://github.com/tipo0407/MacQueue/raw/74ef89b4c632768e9b782550dc8250834077803f/downloads/MacQueue-1.5-Beta.pkg)
