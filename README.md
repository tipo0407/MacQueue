# MacQueue

Keep heavy local builds in order across Claude Code, Codex and Antigravity. See what’s waiting and how long it has waited. When CPU and memory recover, eligible calls continue in their original sessions.

[**Download MacQueue 1.8 Beta for macOS**](https://github.com/tipo0407/MacQueue/raw/9efb67e4d9298b59b36f6faeef803c36fbc749e2/downloads/MacQueue-1.8-Beta.pkg)　·　[SHA-256](SHA256SUMS.txt)　·　[中文升级说明](#中文升级说明)

macOS 13+ · Apple silicon and Intel · English by default · 简体中文

> This beta has an ad hoc app signature. The installer has no Developer ID signature or Apple notarization. macOS may block it. Verify the source and review [Apple’s guidance](https://support.apple.com/102445).

<img src="preview.png" width="360" alt="MacQueue 1.8 shows queue status, resource readings and connected clients.">

## Install or upgrade

1. Wait for the old queue to empty. Quit MacQueue, keep your existing data, and double-click the .pkg under the same macOS account.
2. Press ⌘ Space, open MacQueue and click **MQ**. On a fresh install choose **Enable scheduling** and review any client prompts.
3. **Claude Code and Antigravity** · At launch, MacQueue backs up and extends its standard 540-second hooks. Save work and restart the clients so they read the new timeouts. Custom limits and disabled integrations are preserved.
4. **Codex** · An existing connection keeps its original eight-minute wait to preserve the approved hook. When idle, choose **MQ → Settings → Extend Codex**. Review the changed hook in **Codex Settings → Hooks**, then start a new conversation. New installs can go straight to the hook review.
5. Open **7-day report** to check how many requests waited eight minutes or longer, how many resumed, and what was limiting the Mac at timeout. The latest reports include a breakdown by client. Older versions lack reason counters.

## What changed in 1.8

Choose **MQ → Resources → Inside apps** and select Antigravity, Codex or Claude. Sort by memory, CPU or ten-minute change. Select a process for its local name, PID and parent. Roles are inferred from the executable name, app association and process tree. Several workers can share a role. Some helpers cannot be identified more narrowly.

- **Footprint and RSS** measure different things. Footprint includes compressed memory and can exceed RAM. RSS can count shared pages more than once.
- **Low activity** requires five minutes of very low CPU, unchanged disk counters and stable memory. Waiting for a network response can look idle. Use **Show app** to review open work before closing unused sessions.
- **MQ !** flags sustained growth in a single process. Allow ten minutes of continuous observation. The warning needs at least seven increases across ten one-minute steps and a rise of at least 25% of baseline, with a minimum threshold of 256 MiB and a maximum threshold of 1 GiB. A single jump or a large stable allocation is insufficient. Growth can be legitimate. A change of identity or a sampling gap over ten seconds resets the observation.
- **7-day report** shows the largest individual footprint in each role, the group average, peak RSS, low activity and growth warnings. For multiple Macs, upgrade both so the receiving app can display the new fields. Existing sync settings carry over. Only the source Mac can review and request an exit.

## What is using memory?

Open **MQ → Resources**. Sort groups or individual processes by memory or CPU. A worker such as **Codex · Node** is counted separately from its host. * marks an RSS estimate which can double-count shared memory. Some system CPU readings are smoothed. ↑ marks sustained high use over at least eight seconds. Short-lived and protected processes may be missed.

In **7-day report**, compare category averages and peaks with their values during a memory warning or CPU hold with no tracked build running. These periods can still include work outside the queue. Averages use samples when the group was present. Each column peaks independently.

**Leftovers** shows previously observed agent tools adopted by PID 1 for at least 30 seconds. Only certain user-owned tools with at least 60 seconds of quiet readings and verified identities qualify. Children, terminals, sockets, pipes, writable files and failed checks block cleanup. Detached work may still matter. Check the PID first. Individual confirmation requests a single graceful exit (SIGTERM) after another check. Unsaved work can be lost. MacQueue checks for exit and reports the observed change in estimated available memory. Other activity can affect it. No automatic or forced termination.

## How waiting works

- MacQueue now recognizes more Node build scripts, package-manager development servers, Python HTTP servers, and Docker or Podman launches. Recognized service launches go through the gate, then stagger subsequent work for eight seconds. A running service does not reserve a permanent build slot. Classification is heuristic.

- Lightweight operations usually pass through. Supported heavy commands, such as builds or test suites, wait at the client's pre-tool hook. MacQueue holds the original request. It never saves commands for later execution or silently replays cancelled jobs.
- A standard 1.8 request can wait up to **four hours**. Its client hook is configured for four hours and two minutes to leave a response margin. Earlier client limits still apply. Keep the session and MacQueue open. A timeout, restart, disconnection or cancellation can end a request. Expired calls from prior versions cannot be recovered.
- No new heavy work starts through the managed queue during warning or critical memory pressure. Allow about 15 seconds of normal pressure. Sustained CPU saturation also holds work. CPU recovery takes eight seconds at or below 75%. Long-waiting builds resume in arrival order, one at a time. A fresh warning pauses further releases. Missing completion signals can occupy a slot for up to 30 minutes.
- Auto starts with one heavy slot and can allow two after stable solo samples and budget checks. Additional light-agent capacity is an estimate. MacQueue does not cap RAM, automatically terminate processes, wake an app suspended by macOS or control remote inference. Use only one scheduler per hook.
- Turning scheduling off or quitting hands waiting calls back to their clients. Check the queue before making changes.

## Privacy

Fresh installs are local. Optional aggregate reports include resource statistics by fixed category and process role, activity and growth counters in five-minute intervals (revealing which categories were active), wait counts, release counts and timeout categories. Raw commands, code, conversations, process names, PIDs, project paths and learning profiles are excluded. Existing iCloud and authorized private GitHub settings carry over. Use **Settings → Sync** to check status.

This public repository distributes installers and documentation. To uninstall, let the queue drain, disconnect the clients, disable sync and login, then quit and remove MacQueue. See Help for data locations.

## 中文升级说明

[下载 MacQueue 1.8 Beta 安装包](https://github.com/tipo0407/MacQueue/raw/9efb67e4d9298b59b36f6faeef803c36fbc749e2/downloads/MacQueue-1.8-Beta.pkg)。等旧队列清空并退出 MacQueue，使用同一账户安装。请保留本机数据与原有密钥。通过 Spotlight 打开 MacQueue，点击菜单栏 **MQ → 中文**。

- **资源分析 → 应用内部** 选择 Antigravity、Codex 或 Claude，查看进程角色、足迹、驻留内存、CPU 和 10 分钟变化。点选后在本机核对进程名与 PID。足迹包括压缩内存，驻留内存可能重复统计共享页。
- 连续 5 分钟低 CPU、磁盘计数不变且足迹稳定会标为低活动。**MQ !** 表示观察到持续增长，需检查是否属于正常任务或缓存。建议连续观察至少 10 分钟。进程身份或采样连续性改变会重新计时。
- 低活动不能证明任务已结束。应用内进程保持保护，可点 **切回应用** 确认工作状态。跨设备查看新增角色统计时，两台 Mac 都应升级。
- **资源分析** 可按内存或 CPU 查看进程组和各进程。助手拉起的 Node、Python 和编译工具单独归类。* 包含 RSS 估算，↑ 代表持续高占用。
- **近 7 天报告** 可对比平常和无受管构建但资源紧张时的占用。原同步渠道仅新增固定类别、角色、低活动和增长预警的统计数值，会反映哪些类别活跃。原始进程名、PID、路径和命令不进报告。
- **残留检查** 仅列出曾挂在助手下、失去原父进程至少 30 秒的相关工具。静置至少 60 秒、通过身份与活动检查后才可逐项确认。请先核对 PID，退出可能丢失工作。仅发送一次正常退出请求，不自动清理，不强杀。
- **Antigravity、Claude Code** 的标准旧钩子会自动备份并延长。保存工作后重启这两个客户端，使新配置生效。
- **旧版 Codex** 保留原来的 8 分钟上限，以免现有授权失效。在空闲时点击 **设置 → 延长 Codex 等待**，再到 Codex 设置 → Hooks 审核并开启新会话。
- 标准新配置在原会话内最长等待 4 小时。系统压力消退后自动按序放行，客户端可能更早结束。已取消、已超时或已断开的请求不会重放。请保持客户端和 MacQueue 运行。
- 点击 **近 7 天报告** 查看长等待放行、超时与断开记录。原有同步配置保留。此测试版未经 Developer ID 签名或 Apple 公证，macOS 可能拦截安装。

[Previous 1.7 Beta](https://github.com/tipo0407/MacQueue/raw/da94d7d14a38e721715c95f697ff6ff1a9eab7dc/downloads/MacQueue-1.7-Beta.pkg)
