# MacQueue 4.0 Public Beta

**Review what happened before tightening the queue.** Open **MQ → Review & policy**.

- Replay memory pressure, CPU, worker footprint and queue activity around an event. Flag a slowdown manually if the system did not report pressure.
- Review seven days of local waits, releases, expirations and forecast-only delays. Compare the first minute of similar observed and scheduled workloads when enough evidence exists.
- Choose Responsive, Balanced or Throughput for Auto. A learned reserve adapts to pressure during completed workloads. Existing manual limits are preserved.
- Optionally protect a supported meeting or creative app in the foreground, or start a 30-minute timer.
- Opt in to a local adapter by ID. The v1 protocol lets a cooperating client use the same heavy queue. See [ADAPTERS.md](ADAPTERS.md).

**Upgrade** when your queue is empty. Quit MacQueue, run the installer under the same account, then open MacQueue again. Existing connections and configured private sync are retained. Review any client-specific hook approval. Replay starts with new readings. The installer has no Developer ID signature or Apple notarization. macOS may block it. See [BUILD.md](BUILD.md) for a local build.

**Boundaries**. macOS can still suspend an app. The queue controls starts of supported calls, not running processes. Sampled associations and matched-window comparisons do not establish causation. Replays, comparisons, app focus settings and the adapter list stay local. No default telemetry. No automatic process termination.

## 中文

从 **MQ → 回放与策略** 查看卡顿前后的压力，比较调度等待与恢复，选择智能策略、前台保护或接入社区客户端。完整七天报告在「调度效果」内。已有配置保留。先等队列清空再退出旧版，用同一账户安装并重新打开。回放从升级后开始记录。安装包未经 Apple 公证，系统可能拦截。可从源码自行构建。

MIT · macOS 13+ · Apple silicon and Intel · English and 简体中文
