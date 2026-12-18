# MacQueue

**See what is slowing down your Mac and queue heavy work before the next build starts.** A compact menu bar app for Claude Code, Codex and Antigravity.

[**Download MacQueue 1.5 Beta for macOS**](https://github.com/tipo0407/MacQueue/raw/74ef89b4c632768e9b782550dc8250834077803f/downloads/MacQueue-1.5-Beta.pkg)　·　[SHA-256](SHA256SUMS.txt)　·　[中文升级说明](#中文升级说明)

macOS 13+ · Apple silicon and Intel · English by default · 简体中文

> This beta uses an ad hoc app signature. The installer has no Developer ID signature or Apple notarization. macOS may block it. Check the source and review [Apple’s guidance](https://support.apple.com/102445).

<img src="preview.png" width="360" alt="MacQueue 1.5 shows the estimated number of additional light agents, CPU, memory, queue status and process review.">

## Install or upgrade

1. If you already use MacQueue, wait for the queue to empty and quit the old version. Keep your data folder. Double-click the **.pkg** using the same macOS account.
2. Press ⌘ Space, open MacQueue and click **MQ**. On a fresh install choose **Enable scheduling**. Review the hooks in Codex settings if requested, then start a new session.
3. Click the app row or **Settings** for individual app controls, the heavy task limit, learning, login and sync. Click **中文** to change language.
4. Choose **Review processes** for local diagnostics. Use the main switch to pause scheduling.

## How 1.5 decides when to wait

- **CPU and memory.** New heavy tasks wait under warning or critical memory pressure, or after four seconds of sustained CPU saturation. The CPU threshold is 90%, or 85% when one-minute load reaches 1.5 times the logical core count. A high load average alone does not stop work. CPU recovery needs eight seconds at or below 75%. Memory recovery needs about 15 seconds of normal pressure. Both conditions must clear.
- **Capacity.** The light-agent count is a planning estimate. Each additional session is budgeted at 384 MiB and one quarter of a logical core, leaving CPU and memory reserves. It is separate from heavy task slots. Short tool calls normally pass through even if the estimate is zero.
- **Local learning.** Auto starts with one heavy task. It can allow two when both app and workload categories have at least three stable solo samples, CPU is available and the combined memory estimate fits. Manual limits still observe pressure.
- **Process review.** MacQueue compares process identity, parentage and start time. Only supported tools previously observed beneath an agent and reparented to PID 1 for at least 30 seconds are flagged. Background services can be intentional. Existing or short-lived leftovers may be missed. The review is read-only. No automatic killing or file deletion.

Only supported local tool hooks are scheduled. MacQueue does not cap RAM, suspend running commands, control remote inference or guarantee against every freeze. A request waits up to eight minutes. A client can cancel sooner. Avoid using two schedulers on the same hooks.

## Privacy

Fresh installs stay local. No account or deploy key is required. Optional aggregate reports include resource statistics and queue counts. Raw commands, code, conversations, process names, PIDs, project paths and learned task estimates are excluded from sync. Existing iCloud and authorized private GitHub settings carry over. A paired 1.3 Mac can retrieve its profile from its original private repository using the existing key. Choose **Settings → Sync** to check status.

To uninstall, wait for pending calls to finish, disable app switches, sync and login, quit MacQueue and remove the app. See Help for data locations. The repository distributes installers and documentation. Choose the .pkg link above.

## 中文升级说明

[点击下载 MacQueue 1.5 Beta 安装包](https://github.com/tipo0407/MacQueue/raw/74ef89b4c632768e9b782550dc8250834077803f/downloads/MacQueue-1.5-Beta.pkg)。等队列清空、退出旧版，用原 macOS 账户覆盖安装，保留本机应用数据和密钥。打开 MacQueue，点菜单栏 **MQ → 中文**。三个客户端已合并为一行，点击应用行可逐个设置。原同步授权有效时无需重新配对。此测试版未经 Apple 公证。

轻量 Agent 余量为估计值，和重任务并发上限分开。持续高 CPU 或内存压力会暂缓新重任务，条件恢复后自动放行。「检查残留进程」只提供线索，建议到活动监视器核对。

[Previous 1.4 Beta](https://github.com/tipo0407/MacQueue/raw/cd67d43e2edd63a77fb9b973daac823fcc1bdde9/downloads/MacQueue-1.4-Beta.pkg)
