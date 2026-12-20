# MacQueue local adapter protocol v1

A cooperative client can share the heavy-work queue with Claude Code, Codex and Antigravity. The client decides what to run, owns its permissions and invokes MacQueue before starting work. MacQueue never runs a command from this protocol or loads an extension. No daemon, network port or account is required.

## Connect

1. Open **MQ → Review & policy → Adapters**. Enter an ID such as `my-agent` and choose **Allow adapter**. Use 2–31 lowercase ASCII letters, digits or hyphens, beginning with a letter. The names claude, codex and google are reserved. Up to 12 IDs are allowed.
2. Enable **Scheduling** on the main menu. Allowing a name never installs an integration or modifies another app.
3. Invoke `/usr/bin/perl` using an argument array. Pass `-f`, the absolute path to `MacQueue.app/Contents/Resources/Agent.pl`, `bridge`, and the allowed ID as separate arguments. The user installation is under `~/Applications`. Use the current user's HOME. Send one UTF-8 JSON object on standard input and close the pipe. Read one JSON line on standard output.

Each local ID is a routing label. Any process with the same user privileges could use an allowed ID. Only install clients you trust. Do not use the reply as an authorization for code execution.

## Contract

Before starting, send a fresh opaque ID, unique within this adapter. Do not reuse it across concurrent calls. Use 1–96 ASCII letters, digits, periods, underscores or hyphens. Limit the full input to 4096 bytes. Unknown fields cause an error. Do not send a command, working directory, prompt, filename, project, environment or session transcript.

```json
{"v":1,"event":"before","call":"opaque-42","work":"heavy","maxWait":120}
```

Light work passes immediately. Heavy work participates in the existing FIFO queue and observes system pressure, CPU holds, focus reserve and slot limits. Automatic mode serializes unknown costs. The blocking request stays with the caller. Set maxWait in whole seconds from 1 to 14400, default 14400. Leave a margin for the client deadline. This is a polling deadline, not a real-time guarantee. Keep the parent process alive while waiting.

| decision | Client responsibility |
|---|---|
| pass | MacQueue released the request. Apply normal client permissions. Complete a heavy call in a finally block. |
| bypass | Controller missing, disabled, disconnected or stale on arrival. The caller decides whether to proceed under its own policy. |
| deny | Duplicate, expired or cancelled. Do not run it or retry automatically. |
| closed | Terminal notice processed. An unknown call has no slot to close. |
| error | Bad input or local error. Stop and surface an error. Treat a missing or invalid reply the same way. |

Replies may include waitMs. Send a terminal event with the same ID after a heavy pass, even after cancellation or disconnection. Use failed for an error or a client cancellation. Missing returns expire after 30 minutes. A slot is bookkeeping and cannot stop a running job.

```json
{"v":1,"event":"after","call":"opaque-42"}
```

## Example client in Python 3

This example performs no external work. Use it after allowing my-agent. Replace the demonstration inside try with an already authorized local action.

```python
import json, pathlib, subprocess, uuid

helper = pathlib.Path.home() / "Applications/MacQueue.app/Contents/Resources/Agent.pl"
call = uuid.uuid4().hex

def request(event, **fields):
    packet = dict(v=1, event=event, call=call, **fields)
    proc = subprocess.run(
        ["/usr/bin/perl", "-f", str(helper), "bridge", "my-agent"],
        input=json.dumps(packet), text=True, capture_output=True,
        check=True, timeout=150
    )
    return json.loads(proc.stdout)["decision"]

decision = request("before", work="heavy", maxWait=120)
if decision != "pass":
    raise RuntimeError(decision)
result = "failed"
try:
    print("Ready for the client's authorized work")
    result = "after"
finally:
    if request(result) != "closed":
        raise RuntimeError("Check queue state")
```

This protocol supports admission and local aggregate counts. It provides no task attribution, forecasting, Shadow Mode simulation, automatic hook installation, restart or cleanup. The local queue stores a digest of the adapter ID and call ID, timings and a shared community category. The adapter allowlist is local. Removing an ID releases pending requests to the client. Running work can still send a terminal event.

For a contribution, document the upstream hook type and version, required permissions and timeout behavior. Include offline tests for success, failure, duplicates, cancellation and disconnect. Use fictional data. Run `node BridgeTests.cjs` from the repository root.

## 中文快速接入

在「MQ → 回放与策略 → 社区接入」添加客户端标识，回到主菜单开启调度。示例需先允许 my-agent。添加标识只允许接入，不会自动安装插件，也不会新增第三方客户端的钩子。客户端在执行前提交轻重类型和随机调用标识，等候放行。收到 pass 后仍需遵守原有权限。重任务结束时必须用同一标识提交 after 或 failed。收到 deny 不得执行或自动重试。bypass 表示未接管，由客户端按自己的策略处理。标识不提供身份认证，同一账户下的进程可以使用它。当前接口仅支持排队和本机汇总，不提供任务归属、预测、重启或清理。请勿传入命令、对话、项目路径等隐私信息。
