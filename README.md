# MacQueue

Keep using Claude Code, Codex and Antigravity. MacQueue learns how much memory your local tasks use. Preview queue decisions in Shadow Mode or turn on Scheduling to hold heavy calls until resources recover.

[**Download MacQueue 3.0 Beta for macOS**](https://github.com/tipo0407/MacQueue/raw/ab6ad017076a07aa721902ad54e6b4050ac0e70f/downloads/MacQueue-3.0-Beta.pkg)　·　[SHA-256](SHA256SUMS.txt)　·　[中文升级说明](#中文升级说明)

macOS 13+ · Apple silicon and Intel · English by default · 简体中文

> This beta has an ad hoc app signature. The installer has no Developer ID signature or Apple notarization. macOS may block it. Verify the source and review [Apple’s guidance](https://support.apple.com/102445).

<img src="preview.png" width="360" alt="MacQueue 3.0 menu with app connection indicators.">

*Shadow Mode previews decisions without holding new calls.*

## Install or upgrade

1. Wait for the old queue to empty. Quit MacQueue, keep your existing data, and double-click the .pkg under the same macOS account.
2. Press ⌘ Space, open MacQueue and click **MQ**. On a fresh install choose **Enable scheduling** and review any client prompts.
3. **Claude Code and Antigravity** · At launch, MacQueue backs up and extends its standard 540-second hooks. Save work and restart the clients so they read the new timeouts. Custom limits and disabled integrations are preserved.
4. **Codex** · An existing connection keeps its original eight-minute wait to preserve the approved hook. When idle, choose **MQ → Settings → Extend Codex**. Review the changed hook in **Codex Settings → Hooks**, then start a new conversation. New installs can go straight to the hook review.
5. Open **7-day report** to check how many requests waited eight minutes or longer, how many resumed, and what was limiting the Mac at timeout. The latest reports include a breakdown by client. Older versions lack reason counters.

## Predictive scheduling and Shadow Mode

**Preview first.** Keep Resources, Task tracking, Local stats and Task predictions on. Turn Scheduling off once the queue is empty. The menu shows **Shadow Mode**. New calls run immediately. Select a row in **Tasks & resources → Tasks** for the arrival decision, budget, predicted peak, sampled peak and error where available. A preview evaluates the load at arrival. It cannot tell you how much memory or time a different schedule would have saved.

**Turn Scheduling on** to apply the forecast to new, supported shell calls. After two eligible matches on this Mac, MacQueue predicts the highest of up to eight sampled peaks from the last 14 days and reserves 15% extra in its calculations. A normally light command with a predicted peak of at least 384 MiB joins the heavy queue. For managed calls the admission check includes outstanding reservations. After 90 seconds with no other managed build and healthy sensors, a single task can proceed despite an overestimate. CPU, memory pressure, cooldown and queue limits still apply. This is a start decision. Running processes have no hard memory cap.

**What counts.** Only matched tool callbacks with multiple attributable physical-footprint readings and no observed failure qualify. Ambiguous processes, RSS estimates and calls that escape sampling are skipped. A return alone cannot prove success. The app, working context and exact command must match. If the absolute working directory is unavailable, matching is restricted to the session. Different arguments may start fresh. The older category model and ordinary rules cover cold starts.

**Private by design.** The local profile uses a keyed digest and holds up to 256 entries. The digest, key and per-command history stay on this Mac. Existing opt-in reports add only a numeric mode and summary counts and errors for the recent task window. Overlapping windows should never be added together. Each Mac learns independently. Under **Settings** switch off **Task predictions** to stop new forecasts and training, or use **Details → Reset learning** to clear both learned models. Existing reports and the live task cache are separate.

## Three independent controls

| Menu switch | When enabled | When disabled |
|---|---|---|
| Resources | Whole-Mac process views, CPU and memory trends | Stops the full inventory. Scheduling can still read system pressure. |
| Task tracking | Agent and tool numbers, local call evidence and inferred memory | Stops new task attribution. Scheduling works independently. |
| Scheduling | Holds supported heavy calls when resources are tight | New calls bypass the queue. Task tracking continues if enabled. |

To **observe without queuing**, turn on Resources and Task tracking and turn off Scheduling. Wait for any existing queue to drain before doing this. With just Task tracking on, sampling is restricted to observed clients and their descendants. Task numbers start from observed calls. Prior unassigned peaks cannot be reconstructed.

Upgrades preserve the scheduling choice, app connections and private sync settings. Resources starts on. Task tracking initially follows your previous Local stats setting. After that, Local stats controls report history, learning and sync. Disable Task tracking separately to stop new entries in the bounded local cache. Re-enabling it starts a new observation window. A report shows the latest switch states alongside peaks sampled during the window.

## Tasks and connection checks

Open **MQ → Tasks & resources → Tasks**. For each client, turn on Task tracking and the app switch. Start a new conversation on this Mac and ask it to calculate 2 + 2 with local Python. Approve only the action you intended. A request answered entirely by the model will not run a hook.

- **Half circle** means configured. **Filled circle** means a pair of tool callbacks was observed in the last 15 minutes. A return can include an error. A recent pair does not guarantee that every session is connected.
- **Client** indicates a recognized local runtime. **Desktop** also requires the matching desktop app in the observed parent chain. Check the client's settings if you see only one callback. Old evidence ages out. A new MacQueue launch requires fresh evidence.
- **A** identifies an agent or session, **T** one tool call. Select a row for its local session suffix when available, last signal and current process IDs. The app can identify a Python script by its basename, or show a category such as inline Python, tests or build. Python, Node and other supported workers count toward their inferred task's CPU and memory. A dash means no sample.
- Process attribution is an estimate. A unique compatible worker must appear under the same client within 15 seconds of release and before the recorded return. Descendants can outlive a tool return. Older, shared or overlapping work can remain unresolved. Very short commands may escape sampling. A match never authorizes termination.
- **Private sync** adds numeric aliases, categories, callback status, sampled peaks and unresolved Antigravity Python memory. Each five-minute window retains up to six task summaries. Task aliases are scoped to the source Mac. Script names, session suffixes and process IDs stay local. Task tracking uses a bounded cache of recent callbacks. A session suffix is the last eight characters of a recognized UUID. No transcript access is required.

## Antigravity health and restart checks

Open **MQ → Tasks & resources → Inside apps → Antigravity**. Review these three signals.

- **High memory** flags a single process that stays at or above one quarter of physical RAM for five continuous minutes. The threshold ranges from 2 to 8 GiB. At 16 GiB it is 4 GiB. This check also catches flat, high usage. The separate ten-minute growth detector is unchanged. Neither alert proves a leak.
- **Session activity** uses [native Antigravity hooks](https://antigravity.google/docs/hooks/). Standard, enabled integrations are backed up before adding SessionStart, PreInvocation and Stop. Save work and reopen Antigravity to load the hooks. MacQueue observes session events with Task tracking on. Restart review requires all three switches. Missing evidence stays unconfirmed. A command finishing or an empty queue cannot establish that background work is done.
- **Review restart** is available only on the source Mac. All observed sessions must report `fullyIdle: true`, the latest event must be 30 seconds to 15 minutes old and the Antigravity queue and running list must be clear. Check every window and background task, save work and confirm. MacQueue rechecks the app and session state, requests a normal quit and waits up to 30 seconds for exit before reopening the same app. New activity can interrupt this sequence. Unobserved work may still be running.

Keep MacQueue running. A manual quit and relaunch within five minutes also supports comparison. After about 30 seconds, inspect the footprint change, estimated available memory and system swap. Footprint includes compressed memory. Other apps affect system readings. Reports include only numeric activity counts, flags and measurements. A temporary per-launch digest links events locally. Conversation IDs, prompts, commands and paths are excluded from reports. Codex and Claude support the memory alerts. Restart assistance is limited to the Antigravity desktop app.

## Process roles and growth alerts

Choose **MQ → Tasks & resources → Inside apps** and select Antigravity, Codex or Claude. Sort by memory, CPU or ten-minute change. Select a process for its local name, PID and parent. Roles are inferred from the executable name, app association and process tree. Several workers can share a role. Some helpers cannot be identified more narrowly.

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
- A standard 3.0 request can wait up to **four hours**. Its client hook is configured for four hours and two minutes to leave a response margin. Earlier client limits still apply. Keep the session and MacQueue open. A timeout, restart, disconnection or cancellation can end a request. Expired calls from prior versions cannot be recovered.
- No new heavy work starts through the managed queue during warning or critical memory pressure. Allow about 15 seconds of normal pressure. Sustained CPU saturation also holds work. CPU recovery takes eight seconds at or below 75%. Long-waiting builds resume in arrival order, one at a time. A fresh warning pauses further releases. Missing completion signals can occupy a slot for up to 30 minutes.
- Auto starts with one heavy slot and can allow two after stable solo samples and budget checks. Additional light-agent capacity is an estimate. MacQueue does not cap RAM, automatically terminate processes, wake an app suspended by macOS or control remote inference. Use only one scheduler per hook.
- Turning scheduling off or quitting hands waiting calls back to their clients. Check the queue before making changes.

## Privacy

Fresh installs are local. Optional aggregate reports include resource statistics by fixed category and process role, activity and growth counters in five-minute intervals (revealing which categories were active), wait counts, release counts and timeout categories. Raw commands, code, conversations, process names, PIDs, project paths and learning profiles are excluded. Existing iCloud and authorized private GitHub settings carry over. Use **Settings → Sync** to check status.

This public repository distributes installers and documentation. To uninstall, let the queue drain, disconnect the clients, disable sync and login, then quit and remove MacQueue. See Help for data locations.

## 中文升级说明

[下载 MacQueue 3.0 Beta 安装包](https://github.com/tipo0407/MacQueue/raw/ab6ad017076a07aa721902ad54e6b4050ac0e70f/downloads/MacQueue-3.0-Beta.pkg)。等旧队列清空并退出 MacQueue，使用同一账户安装。请保留本机数据与原有密钥。通过 Spotlight 打开 MacQueue，点击菜单栏 **MQ → 中文**。

### 预测式调度和影子模式

**先预演。** 等队列清空后，保留资源监测和任务追踪，在设置里开启运行记录和任务预测，关闭首页的自动调度。菜单显示「影子模式」。新任务直接运行。在「任务与资源 → 任务」点选一行，可查看到达时的判断、预算、预测峰值、实测峰值和可核对的误差。预演依据当时真实负载，不能据此推算节省的内存或时间。

**再接管。** 打开自动调度后，符合条件的新命令会使用预测。每台 Mac 独立学习，至少有两次有效记录，才会取近 14 天最近 8 次内的最高采样峰值作为预测，再加 15% 余量。普通命令预测达到 384 MiB 就会进入重任务调度。预算检查会计入其他在跑任务的预留量。若连续 90 秒只有预测预算不足、没有其他受管构建且系统读数正常，允许单项试行。CPU、内存压力、冷却期和队列规则仍然生效。已启动的进程没有硬性内存上限。

**有效样本。** 同一应用、工作环境和完整命令须匹配。工作目录不明确时仅在同一会话内匹配。参数变化可能重新学习。只有前后回调配对、未报告失败、进程归属唯一且多次采到物理内存占用的任务才参与学习。过短、归属冲突或只有 RSS 估算的任务会跳过。回传本身不能证明任务成功。

**隐私。** 本机模型保留最多 256 个任务特征。密钥、带密钥的摘要和逐命令学习样本留在本机。已有私有同步只额外增加模式编号和近期窗口的预测计数、误差汇总。各窗口会重叠，请勿累加。关闭「设置 → 任务预测」可停用预测和新样本学习。「学习详情 → 重置学习」可清空两种学习模型。已有报告与实时任务缓存独立保留。

**只追踪、不排队**　打开资源监测和任务追踪，关闭自动调度。新任务直接运行，任务页继续显示助手、任务类别和推断的内存占用。若再关闭资源监测，任务追踪仅采样有回调的客户端及其后代进程。开启调度时仍会检查必要的系统压力信号。

升级会保留之前的调度、接入和同步设置。资源监测默认开启，任务追踪首次沿用原「运行记录」的选择。此后两者独立，关闭运行记录会暂停报告、学习和同步。停止新增本机任务缓存请另关任务追踪，重开后从新调用开始观察。报告展示最近的开关状态与本时段峰值。旧数据无法补回任务归属。

打开 **MQ → 任务与资源 → 任务**。检查任务追踪和对应应用的接入开关。分别在三个应用的新会话中，让它在本机用 Python 计算 2 + 2。仅让模型口算不会触发工具回调。

- 半圆表示已配置，实心圆表示最近 15 分钟内收到同一调用的前后回调。客户端和桌面端会分别标记。回传可能包含错误。重启 MacQueue 后需重新观察真实调用。
- A 是助手或会话编号，T 是单次工具调用编号。点一行可看会话尾号、主会话分组和当前进程号。本机可以显示符合条件的 Python 脚本文件名。内联代码只显示任务类别。
- 归属依据为同一客户端进程树、任务类型和放行后 15 秒内的启动时间。有多个候选会保留未知，旧进程和短任务可能无法匹配。不能凭推断结束进程。
- 私有同步增加数字别名、类别、接入证据与资源峰值。每五分钟最多保留六项任务摘要。脚本名、会话尾号、命令、聊天内容和进程号不会进入报告。

打开 **MQ → 任务与资源 → 应用内部 → Antigravity**。旧版标准接入会先备份，再添加会话开始、模型调用前和停止事件。请保存工作并重新打开 Antigravity 以加载新配置。

- 三款应用的单进程足迹连续 5 分钟达到物理内存的四分之一会提醒。阈值最低 2 GiB、最高 8 GiB。10 分钟持续增长预警仍保留。这两项都不能确诊泄漏。
- 重启复核要求三个开关均开启。只有观察到的会话全部明确报告空闲、最后一次事件距今 30 秒至 15 分钟且 Antigravity 没有受管任务排队或运行，才可申请重启。缺失或无法验证的信号保持未确认。
- 请先确认所有窗口和后台任务都已完成并保存，再点 **确认重启**。工具会再核对一次状态，请求正常退出，最多等待 30 秒，确认退出后才重新打开。不会强制结束。未观察到的任务仍可能运行。
- 保持 MacQueue 运行，手动退出并在 5 分钟内重开也能对比。重开约 30 秒后查看足迹、可用内存估算与全机交换空间的变化。足迹减少不等于释放等量物理内存。
- 只在本地用每次启动独立的摘要关联会话。同步仅新增数字状态、计数与前后测量值。仅 Antigravity 桌面版支持重启助手。

- **资源分析 → 应用内部** 选择 Antigravity、Codex 或 Claude，查看进程角色、足迹、驻留内存、CPU 和 10 分钟变化。点选后在本机核对进程名与 PID。足迹包括压缩内存，驻留内存可能重复统计共享页。
- 连续 5 分钟低 CPU、磁盘计数不变且足迹稳定会标为低活动。**MQ !** 表示观察到持续增长，需检查是否属于正常任务或缓存。建议连续观察至少 10 分钟。进程身份或采样连续性改变会重新计时。
- 低活动不能证明任务已结束。应用内进程保持保护，可点 **切回应用** 确认工作状态。跨设备查看新增角色统计时，两台 Mac 都应升级。
- **资源分析** 可按内存或 CPU 查看进程组和各进程。助手拉起的 Node、Python 和编译工具单独归类。* 包含 RSS 估算，↑ 代表持续高占用。
- **近 7 天报告** 可对比平常和无受管构建但资源紧张时的占用。同步包含固定类别、角色、低活动和增长预警的统计数值，会反映哪些类别活跃。原始进程名、PID、路径和命令不进报告。
- **残留检查** 仅列出曾挂在助手下、失去原父进程至少 30 秒的相关工具。静置至少 60 秒、通过身份与活动检查后才可逐项确认。请先核对 PID，退出可能丢失工作。仅发送一次正常退出请求，不自动清理，不强杀。
- **Antigravity、Claude Code** 的标准旧钩子会自动备份并延长。保存工作后重启这两个客户端，使新配置生效。
- **旧版 Codex** 保留原来的 8 分钟上限，以免现有授权失效。在空闲时点击 **设置 → 延长 Codex 等待**，再到 Codex 设置 → Hooks 审核并开启新会话。
- 标准新配置在原会话内最长等待 4 小时。系统压力消退后自动按序放行，客户端可能更早结束。已取消、已超时或已断开的请求不会重放。请保持客户端和 MacQueue 运行。
- 点击 **近 7 天报告** 查看长等待放行、超时与断开记录。原有同步配置保留。此测试版未经 Developer ID 签名或 Apple 公证，macOS 可能拦截安装。

[Previous 2.1 Beta](https://github.com/tipo0407/MacQueue/raw/3cea39c5120e708b12593bb1e0d6c706c23b09e9/downloads/MacQueue-2.1-Beta.pkg)　·　[2.0 Beta](https://github.com/tipo0407/MacQueue/raw/710554d9935fafdaee4e3500a77ab3a8959c2165/downloads/MacQueue-2.0-Beta.pkg)
