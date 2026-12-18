# OpenMaxDB 复活工程 —— MaxDB 7.5.00 源码学习导读

> 本工作区承载 **OpenMaxDB**（SAP MaxDB 7.5.00 社区 fork）的源码基底与工程文档，
> 复活路线图与决策记录见 [REVIVAL.md](REVIVAL.md)。

三个 Debian 源码包，均来自 Debian 源码池（archive.debian.org 的 UC 镜像，与 sources.debian.org 同源），已用 `.dsc` 内的 MD5 校验（`dpkg-source -x` 自动完成）并应用了 Debian 补丁。

## 1. 三个包是什么

| 目录 | 版本 | 内容 | 大小 |
|---|---|---|---|
| `maxdb-7.5.00/` | 7.5.00.34-7 (2007) | 数据库内核与全部客户端源码（106MB，约 6.4 万文件） | 核心 |
| `maxdb-buildtools/` | 562049-4 (2006) | 构建 MaxDB 所需的私有构建工具链（66MB） | 构建 |
| `maxdb-doc/` | 7.5.00.31-1 (2006) | 官方 HTML 文档（已解压到 `maxdb-doc/doc/maxdb-htmldoc-75/`） | 参考 |

原始 tar 包备份在 `dsc/` 目录，可随时重新解包。

## 2. maxdb-7.5.00 —— 数据库本体

```
maxdb-7.5.00/
├── sources.readme      # 官方《从源码构建 MaxDB》手册，先读这个
├── installsources.pl   # 生成开发环境初始化脚本（imf 工具链入口）
├── changelog
├── MaxDB_ORG/          # 全部源码
│   └── sys/
│       ├── src/        # C/C++ 源码
│       └── desc/       # imf 构建描述文件（*.com / *.mac / *.rel）
├── MaxDB_DEV/          # 编译产物输出目录（现在是空的）
└── debian/             # Debian 打包：25 个 dpatch 补丁 + rules
```

### sys/src 的两套代码体系

**① 两字母目录 = 传统内核模块**（SAP 内部命名，2000 年前后风格）：

- `eo/` — 运行时环境系统层（RTE 底层：内存、任务调度、通信原语，`ven*.c`/`heo*.h`）
- `en/` — 数据库引擎内核（Engine）
- `kb/`、`bd/`、`ak/`、`bw/` 等 — 内核内部子系统（解析、执行、数据访问）
- `cn/` — 通信/网络（vcn85、vcn81 等）
- `pc/` — **SQL 预编译器**（嵌入 SQL 的 C/C++ 预编译）
- `pi/` — 客户端接口实现层
- `ls/` — Loader（批量导入导出）
- `wd/` — WebDAV / Web 管理工具（含 webdbm）
- `livecache/`、`lctools/` — liveCache（APO 内存对象引擎）

命名约定：`v*.c/cpp` = 实现，`h*.h` = 头文件，`g*` = 生成代码；一个模块的文件清单和编译选项写在 `sys/desc/<模块>.com` 里。

**② `SAPDB/` 目录 = 现代 C++ 重构层**（2581 个文件，读代码建议从这里入手）：

- `RunTime/` — 新版运行时环境（RTE）
- `SQLManager/`、`Table/`、`Join/`、`DataAccess/` — SQL 层与执行器
- `Converter/`、`Pager/`、`FreeBlockManagement/` — 存储层（页转换、缓冲、空间管理）
- `Logging/`、`Restart/`、`GarbageCollector/` — 日志与恢复
- `Oms/` — 对象管理服务（liveCache 的 OM）
- `DBM/` — 数据库管理器（dbmcli 的服务端）
- `Interfaces/SQLDBC/` — **SQLDBC 客户端接口**（MaxDB 自己的 CLI，ODBC/JDBC 之下的原生层）
- `PacketInterface/` — 客户端-服务器报文协议
- `WebDAV/`、`WebAgent/`、`XML/` — Web 服务层

### 建议阅读路线

1. `sources.readme` — 理解 V75_00_34 开发树布局（ORG=源码，DEV=产物）
2. `SAPDB/Interfaces/SQLDBC/` — 从客户端 API 进入，向上理解协议
3. `SAPDB/PacketInterface/` — 客户端/服务器报文格式
4. `SAPDB/Converter/` + `Pager/` — 存储引擎核心
5. `SAPDB/SQLManager/` → `Table/Join/` — SQL 执行路径
6. `SAPDB/Logging/` + `Restart/` — 事务恢复
7. 需要看老内核时再用 `sys/desc/*.com` 反查模块归属

## 3. maxdb-buildtools —— 构建工具链

```
maxdb-buildtools/
├── configure / configure.debian   # 顶层配置脚本
└── sys/src/
    ├── base/          # imf / vmake 等构建引擎的 Perl 实现基础
    ├── Perl/          # 环境脚本 + libwww-perl 等
    └── MakeTools/     # Nachtmake、RemoteMake、Buildinfo 等构建调度工具
```

MaxDB 不用 autotools/直接 make，而是用 SAP 自研的 **imf + vmake** 工具链（ Perl 写的），`desc/` 下的 `.com/.mac` 就是它们的 makefile。`maxdb-7.5.00` 的 debian/control 里明确 `Build-Depends: maxdb-buildtools (>= 562049)`。想真正编译数据库才需要它；只读代码可以不看。

## 4. maxdb-doc —— 官方文档

已解压到 `maxdb-doc/doc/maxdb-htmldoc-75/`，入口是 `default.htm`（浏览器打开即全书，261 个顶层条目/6400+ HTML 文件），含概念手册、DBM/SQL 参考、工具手册。

## 5. Debian 补丁（maxdb-7.5.00/debian/patches/00list，25 个）

读源码时注意 Debian 侧已叠加的改动，代表性的：

- `71_gcc4_compile_fixes.dpatch` / `72_cleanup_assembly.dpatch` / `52_assembly_replacements.dpatch` — gcc4 兼容与内嵌汇编清理
- `20_patch_maxdb_paths.dpatch` — 安装路径适配
- `75_buffer_overflow.dpatch` — 缓冲区溢出修复
- `53_python_create_dbproc_returns_cursor.dpatch`、`66_dbapi_py_imports.dpatch` — Python DBAPI 绑定修复
- `64_default_unicode.dpatch` — 默认 Unicode 模式

单个补丁可用 `cat debian/patches/<名字>.dpatch | less` 直接阅读（dpatch = 带 sed/patch 头的 diff）。

## 6. 现实提醒

这是 2006–2007 年的 32 位时代历史源码（dsc 声明架构 i386/amd64/ia64）。在现代系统上完整编译需要旧 gcc、旧 Python 2.3/2.4 和 maxdb-buildtools，代价高；作为学习材料直接读代码 + 读文档即可，不建议在当前环境跑构建。
