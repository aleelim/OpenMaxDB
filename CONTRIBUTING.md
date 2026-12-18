# 贡献指南

感谢关注 **OpenMaxDB**（SAP MaxDB 7.5.00 社区复活 fork）。提交贡献前请先读本指南。

## 新人从哪里开始

1. 读 [README.md](README.md) —— 源码结构与阅读路线（建议从 `SAPDB/Interfaces/SQLDBC/` 入手）
2. 读 [REVIVAL.md](REVIVAL.md) —— 项目章程、路线图与已定决策。**这是唯一权威决策记录**，动手前先看目标与砍单范围（§3 构建砍单），避免做已砍掉的方向（webdbm/WebDAV、32 位、ia64 等）
3. 当前技术主线是**线 B：构建复活**（见 REVIVAL.md §2），可从 B4 尾部剩余的编译错误入手

## 开发环境

构建相关工具链与编语说明见 `maxdb-buildtools/` 与 `dev-env.sh`；`sys/desc/*.com` 是各编译单元的构建描述。现代系统上完整构建仍在攻坚中，见 REVIVAL.md 线 B 状态。

## 提交规范

- Commit message 用一行英文摘要，前缀可选 `docs:` / `fix:` / `B4:` / `ptoc00:` 等模块/阶段名（参照现有历史）
- 每个 commit 保持自包含：能编译、能通过已有自检
- 改动 `ptoc` / 生成头文件管线时，务必跑冒烟编译验证（生成头文件是全内核地基，719 个文件依赖）

## Pull Request 流程

1. Fork / 建分支，一个 PR 聚焦一件事
2. PR 描述里写清楚：改了什么、为什么、影响哪些模块（引用 `sys/desc/<模块>.com`）
3. 涉及行为变更或路线图调整的，先开 issue 讨论，达成一致再动手；决策结果由维护者记入 REVIVAL.md

## 报告问题

开 issue 时请附：环境（OS/gcc/位数）、复现步骤或最小复现文件、期望与实际行为的差异。构建问题请贴完整错误输出与对应 `.com` 构建描述。

## 行为准则

参与社区请遵守 [行为准则](CODE_OF_CONDUCT.md)。

## 许可

向本项目提交的所有贡献均按 **GPL v2**（见 [LICENSE](LICENSE)）授权。
