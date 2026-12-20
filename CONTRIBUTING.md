# Contributing to MacQueue

Small fixes, regression cases, translations and documentation are welcome. Open a pull request against main. Contributions are under the MIT License. Use only code and assets you are entitled to contribute.

1. Fork the project and create a branch. Use macOS 13 or newer with Apple Command Line Tools and Node.js for the test harness.
2. Run `zsh build.sh` to compile the universal app. To avoid affecting live client hooks, use the isolated tests before launching any development build. The app shares its bundle ID and support directory with the installed version.
3. Run `zsh test.zsh` and the focused checks in [BUILD.md](BUILD.md) relevant to the change. For changes to the interface, check both English and Chinese. Describe the steps and results in your PR.
4. Keep raw task details on the originating Mac, preserve the offline default, require explicit user action for feedback and never change a user's security settings. Do not change the update host or add tracking without a design discussion.
5. Use fictional fixtures only. Inspect the staged diff for credentials, identities, machine paths, screenshots, reports and backups. Leave installers, signatures and release checksums to the release maintainer.

For sensitive concerns, read [SECURITY.md](SECURITY.md). GitHub issues and pull requests are public.

## 中文

欢迎提交小修复、回归样例、翻译和文档。请在分支上修改，运行相关测试，说明验证步骤，再向 main 提交 PR。开发版与正式版共用本机配置，建议先跑隔离测试。请保持默认离线、任务明细留在本机，使用虚构数据，不要提交密钥、报告、路径或个人信息。贡献按 MIT 许可提供。

To add a client, start with [the local protocol](ADAPTERS.md) and [its integration tests](BridgeTests.cjs). A new client must remain opt-in. Never hardcode your report destination, credentials or a private installation path.
