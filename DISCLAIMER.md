# MacQueue disclaimer

3.2 Public Beta · December 18, 2026

MacQueue is an independent project. It is not affiliated with Apple, Anthropic, Google or OpenAI. Product names belong to their respective owners.

- This beta estimates resource use and process ownership. Sampling can miss short tasks. A high memory floor alone cannot identify a leak or establish how much memory is safe to recover.
- Only supported local calls with working hooks can be delayed. The app cannot enforce a hard memory limit, prevent all stalls or resume an application suspended by macOS. Client updates, timeouts and crashes may interrupt tasks.
- Save your work, review configuration backups and verify process ownership before requesting an exit or restart. These actions can lose unsaved work. Avoid updating while work is queued.
- Review the distribution source and checksum. The initial 3.2 Public Beta package has no Developer ID signature or Apple notarization. macOS may block it. A checksum alone cannot establish publisher identity.

The MIT License in LICENSE contains the warranty disclaimer and limitation of liability. Nothing here limits rights that applicable law does not allow to be waived.

# MacQueue 免责声明

MacQueue 为独立项目，与 Apple、Anthropic、Google 和 OpenAI 没有隶属或背书关系。相关商标属于各自权利人。

- 测试版依靠采样和推断，可能遗漏短任务或判断错误。常驻偏高无法证明内存泄漏或安全可回收量。
- 调度仅覆盖有效接入的本地调用，无法强制限制内存、保证系统永不卡顿或恢复已被 macOS 挂起的应用。客户端升级、超时或崩溃可能中断任务。
- 退出进程或重启应用可能造成未保存内容丢失。请先保存工作，核实进程归属，检查配置备份。请等待队列清空后再升级。
- 首个 3.2 公开测试安装包未经 Developer ID 签名或 Apple 公证，macOS 可能拦截。请检查来源和校验值。校验值本身无法验证发布者身份。

软件按 MIT 许可证提供，担保与责任限制见 LICENSE。适用法律规定不可放弃的权利不受影响。
