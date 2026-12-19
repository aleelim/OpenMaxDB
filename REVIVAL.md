# OpenMaxDB 复活工程章程

> **OpenMaxDB** — SAP MaxDB 7.5.00 的社区复活 fork。
> 本文档是项目的唯一权威决策记录。

## 0. 已定决策

| 决策项 | 结论 | 日期 |
|---|---|---|
| 项目名称 | **OpenMaxDB**（全球无同名项目，2026-12-18 检索确认） | 2026-12-18 |
| 源码基底 | SAP MaxDB 7.5.00.34-7（GPL v2, SAP AG 2004–2005），经 Debian 源码池取得 | 2026-12-18 |
| 许可证 | 继续 GPL v2 | 2026-12-18 |
| 目标平台 | x86_64 + aarch64 Linux（砍 ia64 / Windows / 32 位） | 2026-12-18 |

**声明（进所有 README/包描述）**：OpenMaxDB is a community fork of SAP MaxDB 7.5.00,
not affiliated with or endorsed by SAP SE. MaxDB is a trademark of SAP SE.

## 1. 资产与来源

```
/work/maxdb/
├── maxdb-7.5.00/       # 数据库源码 156 万行 C/C++（已应用 Debian 25 补丁）
├── maxdb-buildtools/   # 构建工具链：imf/vmake(C+Perl) + ptoc(3362 行 Python)
├── maxdb-doc/          # 官方 HTML 文档
├── dsc/                # Debian 原始源码包（GPL 合规来源链）
└── README.md           # 源码结构导读
```

来源链：archive.debian.org UC 镜像 → `dpkg-source -x`（MD5 已校验）→ 本工作区。

## 2. 路线图

### 线 A：法律与社区启动（1–2 周）
- [x] GitHub 初始仓库 `aleelim/OpenMaxDB` 已建并推送 master（2026-12-18）；org `openmaxdb` 暂缓，后续可在 GitHub 页面 Transfer
- [x] 治理文档：LICENSE（GPL v2）/ CONTRIBUTING / 行为准则 / 上面的商标声明（2026-12-18）
- [ ] （可选）致函 SAP 说明社区 fork

### 线 B：构建复活（1–3 个月）— 技术主线
- [x] **B1 完成（2026-12-18）**：go/no-go 通过。关键发现：生产转换器是 Python 版 ptoc00（C 版 ptoc/pgenc 是独立实现，也已建成作对照）；管线 = mfspl(拆 VDN) → mfcod(提 const/type) → ptoc00 -i。ptoc00 已移植 Python3 并成功生成 ggg00.h/gsp00.h（结构正确：guard/defines/typedefs）
- [x] **B2 完成（2026-12-18）**：544/547 VDN 模块转换成功，492 个生成头文件已按 desc 注册表过滤入库（Makefile/README 等非模块文件正确排除）。5 个已知缺口（vgg10c/vpa04tc/vpc30c/vpc32c/vpa00global.h，非 const/type 内容）
- [x] **B3 完成（2026-12-18）**：编译剖面解密——基础旗标来自 toolvars.pl.tt 第 476 行：`-D$SQLVERSION(-DREL30) -DLINUX -DX86_64 -DSAG` + BIT64；per-file 旗标来自 desc regex 规则（`regex(.*\.cpp$) -except`）。batchcompile.py 用此剖面全量驱动
- [x] **B4 主体完成（2026-12-18）**：**171/269 desc TUs 编译干净（现存文件 86%）**。修复链：25 个 Debian dpatch 实际是构建期补丁（dpkg-source 不含）→ 全部应用；ptoc00 前向声明机制修复（类型注册移到 emit 后）；-J 提取专用 include 选项断开循环；concom not-in 支持；剩余 ~9 个真实尾部问题
- [x] **B4 尾部完成（2026-12-18）**：在册 TU 173/173 语法干净，0 错误。决策与修复：① 18+2 个 liveCache/CppSQL Windows COM 接口文件维持排除（无使用场景、依赖 IDL 链、COM 绑定，REVIVAL.md §3 已定）；② RegUpd_Main 排除（依赖被砍 wd 模块的生成头 sapdbwa_define.h）；③ vak001.h 非法重复 typedef 修复（现代 C++，权威类型在 vsp001.h 数组 typedef）；④ 4 个 TU 补 pascal 基础头显式 include（ggg00/ggg04/gak00/gkb00/vsp001，替代 vmake 的 desc 隐式顺序）；⑤ 构建期占位符用影子 include 目录模拟 setbuildinfo.pl；⑥ 编译剖面补 `-DSAPDB_FAST`（55 个文件引用变体宏，补齐后 Kernel_Version 的缺陷代码不再触发）
- [x] **B5 里程碑 1（2026-12-18）**：`tools/realcompile.py` 真编译驱动（-c -O0）；SAPDB 现代 C++ 层 **173/173 TU 全部产出 x86-64 ELF .o**（13MB），一次通过、零新错误。范围提醒：当前只覆盖 desc/SAPDB/*.com（现代层）；旧内核层（desc 根目录 *.com/*.lib/*.lnk + 两字母目录）尚未纳入，是 desc→CMake 迁移与链接阶段的主体
- [ ] B5（续）：64 位清理持续；**①类根因的关键突破（2026-12-19）**：`sys/src/sp/vsp26` 等**无扩展名文件就是 Pascal 源**（s26find_part 等的定义都在里面）！生成管线 = `mfspl <vdn> → .cod`（剥 VDN 指令）→ **C 版 ptoc（`maxdb-buildtools/pgm/ptoc`，二进制完好）→ .c**。已修复 B2 移植版 ptoc00Lib 的 TokenBoundConcom 初始化顺序 bug（openPart 先于 attachScanner，需缓冲回放）。当前阻塞：C ptoc 对 CLE 方言转义常量（`'\00'`）报 Invalid constant expression——需考古 CLE-compiler 选项或 ptoc 源码（`sys/src/base/ptoc/`）。Python 版 ptoc00 无 procedure 翻译（B2 只移植了头文件路径）。④已完成：RTESys_Spinlock X86_64 走 gcc 内建原子操作（`__sync_bool_compare_and_swap`/`__sync_lock_release`，头文件加 `LINUX && X86_64` 分支 + .c 实现），绕过缺失的 .s 汇编。③已落地：归档/chase 跳过 USE_KGS 内核专用 TU（ven70/78/80/88 的 kgs 引用不再进入 dbmcli）

### 线 C：可运行验证（+1 个月）
- [ ] 建实例 → dbmcli/sqlcli 走通 → CRUD → 崩溃重启不丢数据
- [ ] 发布 `0.1.0-heritage`

### 线 D：现代化与运营（0.1 之后）
- [ ] QATools 测试集 + CI
- [ ] 安全审计（2006 年认证/加密水平，重新开源前必须完成）
- [ ] desc→CMake 渐进迁移（可选）；Python 绑定去留决策
- [ ] 文档站复活（基于 maxdb-doc）

## 3. 构建砍单（第一阶段不构建，代码保留）

webdbm/WebDAV、ia64 目标、32 位路径、python2.3/2.4 绑定、Oms/liveCache 构建目标。

## 4. 风险登记

| 风险 | 应对 |
|---|---|
| ptoc 输出正确性（全内核地基，719 文件依赖 tgg00_） | 确定性源码变换；B1 后立即冒烟编译验证 |
| 全量编译长尾未知 | 机械性修复，接受 1–3 个月区间 |
| 社区冷启动 | B2 生成物入库 + 诚实定位 heritage/教学，直到现代化 |
| 商标 | 改名已定 OpenMaxDB；加免责声明；可选致函 SAP |

## 5. 里程碑时间预期

1–2 名核心维护者：**半年内到 0.1.0-heritage**（参照 Debian 2006–2007 将此代码移植到 gcc4/amd64 的先例）。

## 6. 下一步动作

**B1 检查点**：移植 ptoc → 生成 `ggg00.h` → 冒烟编译第一个内核模块。
