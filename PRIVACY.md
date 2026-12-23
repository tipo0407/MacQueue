# MacQueue privacy policy

4.1 Public Beta · Effective December 22, 2026 · 简体中文见下方

MacQueue runs on your Mac. A fresh install has no account, telemetry, analytics SDK, automatic update traffic or report upload destination. The project maintainers receive no automatic usage or diagnostic reports. This policy describes the MacQueue app. Your operating system, agent clients and websites have their own data practices.

## Local processing

- MacQueue overwrites lifecycle-v41.json on launch and orderly exit even if Local stats is off. The file contains a format version, a state code and one timestamp. Setup checks compare the installed helper with the bundled copy and read the hook settings of configured clients locally. Checks run at launch, after waking, about once per minute and on demand. They do not execute client hooks. The exit marker and check results are excluded from report sync.

- With Resources and Local stats enabled, review-v40.json holds local replay samples, daily counters and comparison windows. Each event covers up to 60 seconds before and 120 seconds after a trigger. Replays hold times, numeric resource readings, category codes, queue counts and the largest inferred task class. No task names, process IDs or call identifiers are in this file. The app retains up to 12 events and 1024 comparison windows from the last seven days while recording. Clear replays removes snapshots and comparisons. Existing daily counters remain. Pausing recording or quitting does not delete stored files.
- Foreground protection is off by default. When enabled it compares the frontmost application bundle ID locally to a built-in list. Only the category can appear in local replays. No window title, screen content, audio or camera is read. The optional timer ends at quit.
- Community adapters are disabled by default. Allowed labels stay in preferences and local control state. The protocol accepts work type, opaque call ID and lifecycle fields. The queue stores a digest, timing and shared category. The client runs separately and may have its own data practices. Replay records, comparison windows, learned buffers and adapter labels are excluded from report sync. Existing aggregate system and queue readings can reflect this activity.

- Resource monitoring reads process names and relationships, identifiers, CPU, memory and activity counters. The app uses these readings to identify sustained memory use and to decide when to let a task start.
- Integrated clients send local hook events. The hook processes command text, working context and session information locally to classify calls and match processes. The task cache can include PIDs, timestamps, aliases, a short session suffix, a restricted Python script basename and keyed digests. Learning uses local samples. The app does not add raw commands, task outputs, prompts, code or project paths to reports.
- Data is stored in ~/Library/Application Support/MacQueue/ and macOS preferences. Configuration backups can contain sensitive client settings. Keep this folder private, including any device keys. The seven-day view does not delete older daily files.
- Resources controls process monitoring. Task tracking controls new call attribution. Turning off Local stats pauses report recording, learning and existing report sync. Turning off Scheduling allows new calls through. The basic queue still uses local pressure and hook information when scheduling is active.

## When network access can occur

- Check daily for updates is off by default. Enabling it triggers a check when due and allows one scheduled check per 24 hours while running. Check now requests the same file manually. The app reads the public SHA256SUMS.txt from raw.githubusercontent.com over HTTPS. GitHub and its network providers can see connection metadata such as your IP address, time and the generic MacQueue user agent. The request includes no device or account ID, installed version, task data, cookies or reports. The latest public version, check time and result are stored locally. No installer is downloaded or run by the check.
- Feedback opens a public GitHub issue form in your browser after confirmation. There is no automatic submission or attachment. GitHub may associate visits with your signed-in account. Anything you publish is public. Never include personal data, diagnostic files, commands, credentials, private project information or screenshots containing them. Source and release links also open GitHub.
- Existing private sync is retained only for previously configured installations. The public installer includes no report repository, keys or sharing invitation. Earlier users can manage their existing iCloud Drive or paired private GitHub backup in Settings → Sync. Recipients include anyone with access to the selected account or repository. If GitHub backup is enabled, it can run when iCloud is unavailable, switched off or slow. Disable both for local-only reporting. Pending reports may sync when re-enabled.
- Those existing sync channels can transfer a random device identifier, Mac family, RAM capacity, time intervals, fixed app and process categories, resource use, control states, activity and prediction counts. These can reveal usage patterns. Current uploads exclude task rows, PIDs, raw process names, script names, paths, prompts, keyed digests, learning profiles and configuration backups. Old backups may contain earlier report formats.

## Controls and deletion

Turn off daily checks in Settings → About. To remove local data, let the queue drain, disconnect the clients, turn off login and any previously enabled sync, quit the app and review the support folder before removing it. Preserve client backups you still need. App removal does not delete the support folder, preferences, cloud copies, Git history or public issues. Manage those separately in your account. For questions, use a public issue with no personal details. For sensitive concerns, see SECURITY.md in the repository.

# MacQueue 隐私政策

4.1 公开测试版 · 2026 年 12 月 22 日起生效

开启资源监测和运行记录后，review-v40.json 保存本机压力片段、每日计数和对照区间。每段最多覆盖事件前 60 秒和后 120 秒，包含时间、数值读数、分组、队列和最大匹配任务的类型。无任务名称、进程号或调用标识。记录期间只保留近七天最多 12 个事件和 1024 个对照区间。「清除回放」移除片段与对照，保留每日计数。暂停或退出不会删除旧文件。

自动前台保护默认关闭。开启后仅在本机比对前台应用标识，回放只记类别，不读取窗口标题、屏幕、音频和摄像头。专注计时退出时结束。社区接入默认关闭，允许列表仅保存在本机。队列记录摘要、时间和共用类别。第三方客户端有自己的数据政策。回放、对照区间、学习追加量和允许列表不参与同步。已配置的设备汇总仍可能体现这些活动。

新安装默认离线运行，无需注册，不含遥测或分析 SDK，没有报告上传目标。维护者不会自动收到使用情况或诊断数据。系统、客户端和网站有各自的数据处理方式。

## 本机处理

- 每次启动和正常退出时，即使关闭本地统计，MacQueue 也会覆盖 lifecycle-v41.json。文件仅有格式版本、状态码和一个时间戳。启动、唤醒、运行期间约每分钟及手动检查时，会在本机比对助手脚本并读取已配置客户端的钩子配置。检查不会执行客户端钩子。退出记录和检查结果均不进入报告同步。

- 资源监测读取进程名、进程关系和编号、CPU、内存及活动计数。接入的客户端会将工具回调交给本机脚本处理。命令、工作环境和会话信息用于任务分类与进程匹配。
- 任务缓存可含进程号、时间、数字别名、会话末尾片段、受限的 Python 文件名和带密钥摘要。学习样本保存在本机。报告不记录完整命令、输出、提示词、代码或项目路径。
- 数据保存在 ~/Library/Application Support/MacQueue/ 和系统偏好设置中。配置备份可能含敏感信息。请勿分享整个目录、备份或设备密钥。七天视图不会自动删除较早的日报。
- 资源监测、任务追踪和自动调度可以分别关闭。关闭运行记录可暂停报告、学习和原有同步。调度开启时仍需读取本机压力与回调信号。

## 联网条件与数据去向

- 自动检查默认关闭。开启后到期时检查，运行期间每 24 小时最多自动检查一次。点击「立即检查」也会访问 GitHub 公开校验文件。GitHub 及其网络服务商可以看到 IP、时间和通用的 MacQueue 客户端标识等连接信息。请求不含设备或账号编号、本机版本、任务、Cookie 或报告。结果与时间留在本机。不会自动下载安装包。
- 确认反馈操作后，浏览器打开 GitHub 公开议题草稿。不会自动提交或附加数据。网站可能关联已登录账号。提交的内容公开可见，请勿上传个人资料、代码、命令、日志、密钥或隐私截图。源码和版本链接也会打开 GitHub。
- 只有原来已配置私有同步的设备保留管理入口。公开安装包不含目标仓库、密钥或共享邀请。可在「设置 → 同步设置」管理原有的 iCloud 和私有 GitHub 备用仓库。有权访问对应账号或仓库的人可能看到报告。若已启用 GitHub 备用通道，在 iCloud 关闭、不可用或延迟时也可能同步。仅本机记录请关闭两个通道。重新启用时可能补传待同步报告。
- 原有私有同步可包含随机设备编号、机型、内存容量、时间段、固定应用与进程类别、资源用量、开关状态、活动和预测统计，可能反映使用习惯。新上传不含逐条任务、进程号、原始进程名、脚本名、路径、提示词、摘要密钥、学习模型或配置备份。旧备份可能沿用早期格式。

## 关闭与清理

在「设置 → 关于」关闭自动检查。卸载时请等队列清空，断开客户端、登录启动和原有同步，退出应用后再检查本机数据目录。清理前保留仍需要的配置备份。删除应用不会删除数据目录、偏好设置、云端副本、Git 历史或公开议题，需分别管理。如需咨询，请用不含个人信息的公开议题。敏感问题请查看仓库的 SECURITY.md。
