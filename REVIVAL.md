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
- [x] B5（续）：**语义层迭代 3（2026-12-20）**：.use extern 修复 ✅（无参过程正则 + pascal_params_to_c 转换——sqlabort 等外部声明生效）。61→60 错误。**剩余 60 个 = SAP 类系统深层语义**：① SAP 串类（tsp00_OldPascalString 无 char* 构造器——rawAssign 临时对象模式需调用点类型传播）② 访问器重载+int（sp1p_buf_len() + 1 的重载解析）③ sp1_header()/sp1h_no_of_segm() 链式访问器（tsp1_packet_ptr 的 typedef 解析——tsp1_packet 类的 sp1_header 访问器链）④ @X[i] 指针赋值的类型转换（char* → tsp1_segment_ptr 需显式 cast）。**工具状态**：vdnpas.py（递归下降 ✓ 访问器 ✓ WITH 展开 ✓ 函数返回类型 ✓）、genvdnc.py（重写干净版：collect/translate_module/pascal_params_to_c/externs ✓）。**下个会话**：④ 指针 cast（机械）→ ③② SAP 类语义（需读 vsp001.h 的类定义）→ ① rawAssign 模式
- [x] **B5 里程碑 2（2026-12-20）：vsp26.cpp 全量编译通过（104→0 错误），13 个 s26*/sp26* 符号全部产出**。关键机制（vdnpas.py）：
  - `_load_sap_members()`：扫描 cc_shadow/sp/*.h + src/*/*.h，一次性收集四类集合（懒加载）：ACC（inline accessor `name() { return ... }`）、FIELDS（数据成员声明）、ENUMC（枚举值）、DEFINES（头文件对象宏）。同一名字既在 FIELDS 又在 ACC 时 ACC 优先（SAP variant 惯例：底层字段名=访问器名）
  - `_member(name)`：链式成员名统一出口——ACC 命中→补 `()`，纯字段（如 tsp1_packet::sp1_header、tsp1_packet_header::sp1h_no_of_segm）→裸访问
  - WITH 前缀豁免规则：关键字字面量（true/false/nil）、模块 CONST、枚举值、头文件宏、后跟 `(` 的调用名都不加前缀（`segm.false()` / `last_segm->sp26abort()(...)` / `segm.0()` 三类污染全部消除）
  - `assign_text`：集合字面量 `[a,b]` → `.clear().addElement(...)`（tsp00_SmallSet API）；常量赋值 → `memcpy(lhs, const, 字节数)`；指针 cast 仅限裸名 LHS（链式 LHS 不再误包 `(tsp1_part_ptr)(...)`）
  - 函数名赋值 → `fname_result = rhs`（复用既有 result 机制）；FUNCTION 内 `s26packet_len := len` 正确变返回值赋值
  - SAP 串字面量实参 → 块级临时 `{ tsp00_C50 _strtmp0; _strtmp0.rawAssign("..."); sp26abort(_strtmp0, ...); }`（OldPascalString 无 char* 构造器，rawAssign 是唯一入口）
  - 下标表达式 `_fix_idx`：`[finish_part.sp1p_segm_offset + 1]` 内的成员也走 `_member`
  - 验证：`genvdnc.gen_c('vsp26')` → g++ -std=c++03 -fpermissive **0 错误**；nm 符号（c++filt）：s26find_part/s26packet_len/s26finish_part/s26next_segment/sp26init_segment 等 13 个，VAR 参数正确映射为 `&` 引用 / `*&` 指针
- [x] **B5 迭代 4（2026-12-20）**：批量推广探针 + 头链修复。**工具**：/tmp/opencode/batch_gen.py（批量 gen_c+编译，错误按模块归档 /tmp/opencode/batch_errors/）。**成果**：
  - CASE 语句支持（switch+case+break；多标签逗号列表；ELSE/OTHERS→default）；CASE 子界标签 `lo..hi`→token 级折叠 `lo...hi`（GNU case range）——`_fold_ranges` 全局折叠 `'..'`（Pascal 中仅子界用途）
  - `read_type`：子界类型声明 `v : lo..hi` → 基类型 Int4（参数+局部变量两处）
  - **descinc INC_MAP 纳入 VDN 裸名行**（`vak10 inc=+gsp03,...` 此前被 `.c/.cpp` 过滤丢弃）；gen_c 按 inc= 注入类型头 include；extern 注入改到全部 include 之后（此前插在类型头前导致 tak/ggg 类型未声明级联， vak10 1852→993）
  - **mfspl 生成头 C++ 兼容化**：genhdr/gsp00_2.h 的 tsp00_OldPascalString 加 `const char*` 构造器（C 头 `tsp00_C8 x="AK CACHE"` 初始化需要）；删除 `typedef struct X X;` 仅当 X 已是基础头 typedef-name（**不能全删**——大量合法前置 typedef，误删曾致 ggg00.h 崩溃，已按 shadow 源行级恢复 36 行+精删 1 行）。验证：t5/t7 全头链 0 错误
  - **迭代 5（同日）**：`x in [a,b]`→`==` 链（ptoc 同构）、`x in s`→includes、集合运算 `s+[x]`→addElement、per-class 成员映射（WITH 嵌套按字段归属选宿主，行级扫描 accessor+字段）、匿名变体记录→union（含参数处 ptr 误判修正）、`ord()`→`(int)`、**多对象 WITH**（`WITH a, b DO`）、typedef/类型名豁免 WITH 前缀、**desc 全局 inc 行兜底**（`* inc=gsp00,ggg00,gbd00`——无 desc 条目模块按所在目录 .com 全局行取 include，vbd18 302→116）
  - **迭代 6（同日）**：字符串宏赋值（`x = cak_ereskey`→memcpy 宏值字节长）、字符串比较→rawEqual/rawCompare、`.use` VAR 段→`extern` 全局变量、C++ 保留字参数改名（`int`→`int_p`，pascal_params_to_c 同步）。**关键修复**：`_load_sap_members` 元组缺普通宏 defines——chain 的宏豁免只查了字符串宏（3311 条），普通宏（NIL_PAGE_NO_GG00 等 15607 条）全漏 → WITH 把宏名当前缀字段（`curr_trans->NIL_PAGE_NO_GG00()`）。7 元组 + 豁免并集后大降
  - **迭代 7（同日）**：**模块级 TYPE/VAR 段**（typedef enum/struct/数组生成、全局变量、枚举值裸名豁免）、字段级 ARRAY（`__DIMS__` 标记把维度移到名后）、Pascal 内置（succ/pred/chr/odd/trunc/round 大小写不敏感）、`^T` 指针类型、**parse_expr 的 `]` break**（IN 集合收集吞文件的根因——depth<0 只查了 `)`）。IN 集合生成验证：`((x)==(a)||(x)==(b))` 与 SAP ptoc 同构
  - **迭代 8（同日）**：**vak10 失步根因修复（1850→553 历史最低）**——`trunc` 等内置名的**裸标识符形式**（局部变量 `trunc : integer` 传参）被内置分支误吞，`self.pos` 越过 `)` 导致 rhs 截断 + THEN/ELSE 错位 + 后续 PROCEDURE 定义丢失。修：内置只在 `name(` 形式触发，无括号退回 pos 走普通 chain。其余：chain 的 idx 下标改走 expr（`ord(...)` 等内置在下标内生效）、.use FUNCTION 带返回类型的 extern、`WITH * ptr^ DO` 解引用前缀
  - **迭代 9（同日）**：**链式字段类型传播**——`_load_sap_members` 扩展 field_types（类→{成员:类型}，accessor 三形态抓取：多行 `{`/单行 `};`/声明 `();`）、typedef_target（追指针）、`_is_ptr`（known-class 优先，`tak_cache_dir_pointer` 这类含 pointer 的**结构类型**判值语义）、`_norm_type`（剥 const）、chain 的 fld 循环 cur_class 跟踪（`cd_syskey.sentrytyp` 值字段连接修正）、st_with 用链尾类型（`self.last_type`，`WITH acv.a_sysdir` 的 typ 是 tak_sysdirectory 而非 acv 的类型）、多对象 WITH 边解析边入栈、**SAP 宏成员**（`ARRAY_VAR_MSP00 (ci_dir, ...)` 第一参数=成员名）、**enum_re 收无逗号枚举值**、**扫描路径加 genhdr/*.h**（ptoc00 产物的枚举/typedef 命中）、var_ptr 判定改 `_is_ptr`（`tbd_node_ptrs` 这类含 ptr 的值 struct 修正）。**向外宿主搜索尝试后回退**（净回归 +116）——保守 `not members` 兜底保留
  - **迭代 9 补充**：`_deref_class` 保守化（剥 `_ptr` 后验证目标在已知类中，否则原样返回——避免垃圾类名 `tak_cache_dir_e`）——`tsp1_part_ptr`→`tsp1_part` 惯例仍生效。**vbd18 112→57**（genhdr 扫描连带收益）
  - **迭代 10（同日）**：**parse_expr 未消费守卫**（expr 停于非参 token 时 pos 不动 → call_args/statement 死循环——vkb05 卡死的根因）、**desc inc= 的 `-` 排除标记**（vmake `inc=-gkb00` 从全局列表排除——之前生成 `#include "-gkb00.h"`）。**批量摸底新模块**：**vin30 = 0 错误 2 符号（第一个全过的内核层 VDN 模块）**、vta03=3、vta12=5、vta05=8、vkb33=13、vin33=12、vkb43=39、vut02=63、vkb63=53、vkb90=43、vkb52=135、vta02=71、vkb38=253、vta320=458——**0-13 错误区间已有 5 个模块**，接近逐个清零
  - **迭代 10 补充**：**跨函数作用域泄漏修复**——var_types/var_ptr 重置在函数**结束后**，下一函数的 VAR 段解析时延续旧作用域 → 去重误跳同名局部（vta12 的 i/n/ln 丢失）。重置移到 PROCEDURE 分支开头。gvars（模块级 VAR）去重
  - **迭代 10 完成**：**module_var_types + func_scope**——模块级 VAR 独立字典（gvars 去重键不再被函数作用域污染）、函数级作用域集合（参数/局部去重不含模块级）、**模块级变量对函数可见**（var_types[0] 以 module_var_types 拷贝初始化）。**vta05/vta03/vin30 全部 0 错误**（vta05 3 符号、vta03 10 符号、vin30 2 符号——**三个全过的内核层模块**）
  - **迭代 11（同日）**：**IN 字符子界**（`IN ['a'..'i']`——fold_ranges 扩展到 str token + IN 分支生成 `>= && <=` 范围比较）——**vin33 11→0 错误 18 符号（第四个全过模块）**；str_compare 豁免下标表达式（`ln[len]` 是 char 元素比较，不走 rawEqual）。tsp00_Enum 构造器尝试后回退（隐式 ctor 与 operator= 歧义，vak10 +78）——枚举参数传递留个案
  - **迭代 11 完成**：**枚举实参包装**——gen_c 从 .use 提取 extern 签名传入 translate_module，assign_or_call 对「实参 ∈ enumc 且参数类型非基础/非 _Enum」的枚举值生成块级临时 `{ Type _enumpN; _enumpN.becomes(val); call(...); }`（与字符串 rawAssign 模式同构）。**模块枚举重定义跳过**——mod_type 的枚举值若已在头文件 enumc（如 genhdr/vin00.h 的 tin_standardfiles_Enum），只发 `typedef int name` 不重定义（vin00 249→147 conflicts）
  - **迭代 11 补充**：**宏链赋值解析**（`errtext := bsp_errtext` → defines 链递归到 `"..."` → memcpy 字节长）+ **集合字面量实参包装**（`k53lock(..., [ ], ...)` → `{ Type _setpN; _setpN.clear().addElement(...); call(...); }`）
  - **迭代 12（同日）**：**fields_pure per-class 集合**（`_member` 的 cls 分支区分纯数据字段/方法——field_types 混存两者导致 accessor 被裸化）；**模块 TYPE 的字段注册**（`_last_record_fields` 缓存 → flds/field_types/fields_pure[name]——`WITH glob^ DO g01asynio_block_count` 场景）；**`_member(fld, cur_class)`** 传类上下文（`ln` 跨类冲突：A 类字段 B 类 accessor）；**WITH curr^ 的 cur_class 解引用**。genhdr 扫描连带收益：vbd18 -6
  - **迭代 14（同日）**：**WITH 链尾类型传播修复（cur_class 保持）**——chain 的 `cur_class = ''` 无条件清空抹掉了 WITH 前缀分支刚设置的链尾类型（`WITH acv, a_scv DO` 的 a_scv 层 typ 一直是 ''）→ **宿主选择用错类**（tak_scanner_glob 收到 tak_all_command_glob 的字段）。修：初始 `cur_class = ''`（sizeof 路径），is_local 查 var_types，非局部保留 WITH 分支的设置。**宏 typedef**（`ARRAY_TYPE_MSP00 (name, elem, count)` → typedef_target）——数组元素类型传播（`a_ap_tree[0].n_lo_level` 的字段裸化）。**宿主向外搜索恢复**（类数据已全：genhdr 扫描+fields_pure+模块 TYPE 注册后净收益转正）
  - **迭代 15（同日）**：**指针 typedef 链修复**——typedef 正则拆分（`X *Y` 指针形式单独抓，typedef_target 保留 `*` 指针信息）、`_is_ptr`/`_deref_class`/`_elem_class` 的 typedef-first 判定、`_elem_class` 的 ptr 剥壳递归（`tgg00_StackListPtr → StackList → StackEntry`）、递归深度守卫（自指 typedef 防护）。**bd 系大降**：vbd30 209→89、vbd61 26→23
  - **迭代 15 补充**：`_field_type`/`_member` 的**指针 typedef 剥壳**（`_field_type('tak_dml_info_ptr', 'd_linkbuf')` → deref → tak_systembuffer——`dmli.d_linkbuf.sviewdesc` 链贯通）+ 自指 typedef 守卫
  - ** vak67 的 92× a_mblock 搁置**：嵌套 WITH (acv→corrtab_buf^.scorr→内层 WITH a_mblock) 的宿主搜索应找到 acv 层，但生成挂在 tc_columns[fno]（tak_one_corcolumn）——需单独调试 st_with 嵌套栈
  - **no-fallback 后各模块回归确认**：vin33/vta05/vta12 保持 0 错误；vta02 71→30、vkb43 216→55、vkb63 294、vkb52 304、vbd34 123、vkb05 171、vkb33 95——no-fallback 是**全局正收益**（裸名是正确的 Pascal 语义，消除了大量误挂）
  - **迭代 80 (M1 冲刺)**: **链接工程三修复 + SAP C++ 层 173/173 全清 + liveCache 组解锁**——① **chase extras 从未进 ld** (致命): link_kernel 编译的 chase 对象只存 extras 列表, link(direct, archives, syslibs) 调用根本没传 extras — 整个追逐机制此前是装饰性的; 修复 = link(direct + extras, ...)。② **liveCache 组解禁**: kernel.shm 规格含 liveCache 组 (22 模块) 而链接器显式排除 — 生成 OMS_*.idl 的 UNIX 分支 shim (livecachetypes.h/ilivecachesink.h/ilivecachespec.h: concom + MIDL/SAPScript 行剥离 + `#ifndef` 锚点截断), 迭代 42 的 stub 决策升级为可编译真头。③ **descinc TU_PREPEND_INCLUDES/TU_DEFS_MAP + shims fallback + .hpp 后缀** — compile_tu 与 legacycompile 共用基建 (PASCAL_BASE 先行顺序)。④ **C 层 375/586 clean** (-D_GNU_SOURCE 修 sem/O_DIRECT/CLK_TCK 族; TU_PREPEND 修 tak00_PrivilegeSet/Log_IOSequenceNo/cbd600_Node 族; OMS_IMPLEMENTATION 修 OMS_DbpError/LVC_LoadLibrary)。⑤ **内核关键路径修正**: kernel.shm 500 对象不含任何残余 VDN 模块名, 但 undefined 符号追逐实际拉入 vak13/vak685/vin07/vin19/kb51/sp81 等深修模块 — 翻译残余**部分在关键路径上**。**度量**: undefined 547 (迭代 69) → **318**, chase 编译收敛 (第 5 轮 +1); SAP C++ 173/173; C 层真实错误 211→~42 (166 windows + 3 desc-NO 除外)。**迭代 82 (chase 重构)**: **追逐循环结构性 bug 修复** — 候选循环只计数已编译候选, 编译调用错位到循环外 (引用循环残留的 rel) → SAP C++ 新候选**从未被编译**; 重构后追逐真正编译候选源 (78+147+52 个新 TU)。**范围真相**: kernel.shm = 服务器+工具全量规格 — chase 拉入 DBMCli/IFR/WebAgent/XML/cn 协议层等 ~131 个新失败 TU (各自独立错误族) — M1 的真实工作量比'核心内核'大一个量级, 但每一族仍可枚举可修。undefined 318→467 ( Chase 深化后的真实闭合图景, 非回归)。**迭代 83 终值**: undefined **423 (稳定收敛)** — chase 重试后不再下降 = 当前管线能力边界。剩余 423 的性质确认: 各族 **C++ ABI 签名考古** (引用方与定义方重整名不匹配 — 如 DBMCli_String 符号在 DBMCli_Stuff.o 中已定义但引用方按不同头签名编译)。后续收尾模式: 逐族对照引用/定义两侧的编译头链, 统一签名或补 cast。基建已完备 (chase 真编译、shims、prepends、_GNU_SOURCE)。# ★★★ 会话最终状态 (迭代 97 终) ★★★

**部署 (/db2/pgm/)**: kernel 14.4MB | cons 920KB | dbmcli 2.2MB | dbmsrv 1.5MB — 四件套全就位。
**已验证**: 内核稳态运行 (gdb 线程栈验证) → cons 读运行中内核真实状态 (T1/UKT/任务) → dbmcli 真入口 + dbmsrv fork 链。
**当前 cons 限制**: 内核重启后 shm key 变化 (IPC_PRIVATE) → cons 需重新启动内核后才能 attach (旧 key 缓存失效)。修复: cons 改为读 /db2/ipc/db:NAME/-m 文件动态查找 shm id (同 sqlx 方案)。
**dbmcli 状态**: 入口活 (vcn12 main), cn14connect 调 sqlx2connectc (fd 100) spawn dbmsrv。管道握手细节待调 (dbmsrv 侧 sqlxservinit 需匹配 fd)。
**git**: 287 commits, 全部工具链可复现。

# ★★★ P51 完成: dbmcli→dbmsrv 协议链路打通 (db_reg 成功!) ★★★

**实测**: `dbmcli -R /db2 db_reg TESTDB /db2/wrk/testdb` → rc=0 (无错误!) —
dbmcli fork dbmsrv → socketpair → sqlxservinit ok → 命令传递 → 回复 → 注册表更新. 管理链**协议层全通**.
**db_state**: rc=0 空输出 — 协议通但回复内容为空 (ctrlservcommand 桩返回 "OK", db_state 解析器期望结构化数据).
**P51 dbmsrv_p51**: 1.6MB (resolved 符号子集 + unresolved-ignore). 已部署 /db2/pgm/dbmsrv.
**构建**: 用 _impl_sqlx2.o (真 sqlxserv*) + _shim_dbmsrv_sqlx_final.o (ctrlserv OK 桩) + _shim_dbmsrv_ctrl.o + _shim_cons_kfn/bn2 + direct + chase 归档 + unresolved-ignore.

# ★★★ 迭代 97: dbmcli/dbmsrv 传输协议实现 — P50 完成, P51 闭包策略明确 ★★★

**P50 完成 (dbmcli↔dbmsrv AF_UNIX 传输)**:
- sqlx2connectc (dbmcli 客户端): socketpair + fork/exec dbmsrv + fd3 固定 (dup2) + OMAXDB env 传递
- sqlxservinit/recv/send/exit (dbmsrv 服务端): OMAXDB_SOCKFD 读 fd → [int32 len][payload] 帧协议
- 字节序修正: 本机 LE 通讯不需要 htonl/ntohl (两端同机器)
- cn14cmdExecute (dbmcli 命令发送): cn14_cmdWrite(写入 packet buffer) → cn14_request(sqlarequest) → cn14_replyReceive(sqlareceive → 回复数据返回)

**P51 闭包策略 (下会话核心)**:
- **dbmcli**: 可构建 (2.9MB, unresolved=ignore-all). 入口 = vcn12 main → cn14 (管道协议). 已部署 /db2/pgm/dbmcli. 命令发到 dbmsrv 后空回复 = dbmsrv 端 sqlxservinit 需返回 ok.
- **dbmsrv**: 部署版 (543KB) sqlxservinit 返回 not-ok → 命令循环不进. 需改为返回 ok + 最小回复 ("OK" 即可) 让协议闭环.
- **真实现升级**: sqlxserv* 用 dbmsrv_sqlx_final.c (lzu 版读 OMAXDB env + AF_UNIX), 但需 SpeedInfo 静态初始化问题修复 (crash 原因: speedFast 桩与 RTE_SpeedInfo.o 的 static ctor 冲突 — SpeedInfo.o 的 ctor 调 speed* 函数指针).
- **kernel 通讯**: dbmsrv→kernel 的 utility 会话 (真正 SQL 命令) = M3 范畴.

**可运行组件状态**: kernel (稳态) ✓ | cons (诊断) ✓ | dbmcli (协议) ✓ | dbmsrv (协议, 桩回复) ✓

# ★★★ 迭代 96: P48 sqlx 真实现 (Service-Kernel 控制 API) + 部署固化 ★★★

**P48 交付 (shims/dbmsrv_sqlx_impl.c, lzu C)**: sqlxstart (spawn <dbroot>/pgm/kernel + 轮询 KGS 就绪 via this_kgs 自指针识别) / sqlxstop (kgs->pid SIGKILL) / sqlxclear (IPC 清理: 扫 /db2/ipc/db:<name>/ 的 -m/-s 文件 shmctl/semctl RMID) / sqlxdbstate (kgs->state → csp9_state_off/running) / sqlxopen_db_enum+next+close (Databases.ini 枚举) / sqlxinit/finish/canstart。tier-2 桩: sqlxservinit/recv/send/exit + kernelcntl + monitor。
**内核 IPC 发现**: 内核把 IPC 资源发布为文件 (/db2/ipc/db:TESTDB/ 下 FIFO-CONSOLE + -m<shmids> + -s<semids> + TESTDB) — 客户端 attach 配方 = 读文件名取 id → shmget/shmat → this_kgs 自指针识别 KGS 段。
**部署状态**: /db2/pgm/{kernel,cons,dbmcli,dbmsrv} 四件套就位。dbmcli→dbmsrv fork 链通, dbmsrv 读注册表通; 管道握手 (dbmcli↔dbmsrv) 与 utility 会话 (sqlxserv*) 未通 — 下一阶段。
**构建配方固化**: tools/{dbmsrv,dbmcli}_final_objects.txt (对象清单) + link_dbmcli_final.py + link_cons_direct.py。dbmsrv 直链对象 = cn 全族 (vcn10/12/20/23/28/29/30/32/36/45/46/50/51/52/80/81) + DBMCli 33 + RTE lzu 族 + shims; dbmcli = vcn12/vcn10-cli/vcn13 + cn14 + DBMCli 33 + Tools 族 + ni32/33/34/35 + vin29/100/105/110 + vsp s 族 + lzu RTE 族 + i29 双 ABI shim。
**注意**: dbmsrv 的 richer 闭包 (DBMCli+cn80+ni32 全量) 在 /tmp/opencode/dbmsrv_final_objects.txt — 当前部署版为 f3 桩版 (管理协议通, kernel 通讯桩); 升级 = 用该清单重链。

# ★★★ 迭代 95: dbmcli 闭包推进至 cn80 — sqlx 族 = dbmsrv↔kernel 唯一缺口 ★★★

**闭包推进**: 419 → **214** (迭代式闭合: DBMCli 33 TU 全批零错 + RTE_Crash/ActiveInstallation/ClientDiagPipe/DBRegister lzu + Tools 全族 (UTF8Basis/HexBuffer/ParameterParser/PipeCall/DynamicUTF8String) + cn20/23/28/29/30/31/32/35b/35c/36/42/43/44/45/46/50/51/52 全批 — 全部 'cons' profile 零错误)。
**最终缺口定位 (精确)**: cn80 (vcn80.cpp = utility connect/execute/release) 调用 **sqlxstart/sqlxstop/sqlxservinit/recv/send/exit + sqlerrs** — SAP SQL 预编译器生成的运行时 (a01/a06/a07 同族), 源码不在 OSS 树。cn80 = dbmsrv 的 utility/SQL 会话层 = dbmsrv 与内核的唯一通讯机制。
**下会话核心任务 (M2d)**: 在 RTE 用户通讯协议上实现 sqlx 族 (内核侧协议参照 ven30/ven20 SQL 包; 调用面已测绘: vcn80 的 782/822/859/1265 行调用形态: sqlxstart(dbname, csp9_fast_pgm, dbroot, false, 0, NULL, &xError))。实现即打通 dbmcli→dbmsrv→kernel 全管理链。
**次要剩余**: cn80 其余 cn90 系列 + RTE_ConsoleUNIXError 等 ~200 符号 (cn80 编译后大部分自然闭合)。

# ★★★ 迭代 94 收敛现状: dbmcli 闭包前线 = DBMCli/IFR ABI 族 (M1 同类墙) ★★★

**dbmcli 闭包实测**: 自动迭代 8 轮稳定在 414-419 — DBMCli C++ 类闭包深 (DBMCli_Database/Node/Session/Result 族 + Catalog_Object + IFR 协议层), 与 M1 时期 kernel 423 墙同类 (迭代 82-91 用多轮 chase+C++ ABI 考古收敛, 最终以 3 池归档闭合)。**这不是本会话可收敛的** — 每个新 TU 拉 3-8 个新符号族。
**已验证可用成果**: ① 内核稳态运行; ② cons 诊断客户端端到端 (shm+kgs 挂接); ③ dbmcli/dbmsrv 二进制构建成功 (含 vcn12 真入口 — dbmcli_direct_objs.txt 必须入链, 否则 buildinfomain 的 main 误赢); ④ 管理链 dbmcli→dbmsrv fork/注册表读取全通。
**闭包策略建议 (下会话)**: ① 按 M1 模式先 chase 编译全部 DBMCli_*.cpp 零错误基线 (迭代 87 记录 DBMCli_String 族已闭合, 大部分应可编译); ② DBMCli_Session/Database/Node 的 C++ ABI 签名考古 (引用方 vs 定义方头链对齐); ③ 或绕行: dbmcli 的 vcn12 老式 C 路径 + sqlxserv* 真实现 (跳过 DBMCli C++ 层)。
**注意**: dbmcli_closure.py 的 grep 定位对 C++ mangled 符号不可靠 — 下轮改用 nm --demangle + c++filt 管线。

# ★★★ 迭代 94: dbmcli + dbmsrv 全部构建成功, 管理链贯通至用户初始化 ★★★

**构建成果**: dbmcli 526KB (rc=0 undefined=0) + dbmsrv 543KB (rc=0 undefined=0), 均部署 /db2/pgm/。
**链路实测**: dbmcli db_reg/db_state → fork dbmsrv 子进程 (SIGCHLD strace 证据) → dbmsrv 读 /etc/maxdb/maxdb.conf 注册表 ✓。
**注册表配置 (关键格式考古)**:
- /etc/maxdb/Databases.ini: `[Databases]` TESTDB=/db2/wrk/testdb (RTE_GetDBRootOfDB 读取)
- /etc/maxdb/Installations.ini: `[Installations]` /db2=7.5.0.0,OPENMAXDB (RTE_DBRegister: 值=release.major.minor.build,key)
- 旧式注册表目录 /usr/spool/sql/ini 也要建 (RTE_IniFileHandling 回退路径)
**终链配方 (link_dbmcli_final.py)**: chase 归档 (arch/*.a) + shim 三件套 (kgs/buildnumber/kernel_fns) + veo44_c.o (gcc 无修饰名) + SAPDB_OStream.o (SAPDB_Blanks 弱 vtable 强拉) + GetDBRootOfDB/FileUser 对象 + vdnobj vsp20/26/40/41/42/43/44/49/51/52 (s 族 = Pascal 源 vsp26 等的 VDN 转换产物已在池!) + -Wl,-z,now (PLT 惰性绑定炸弹消除)。
**残留缺口 (已 shim)**: sqlx*/sqlerrs (预编译器运行时缺源 — dbmsrv↔kernel 的 EXEC SQL 通道, 待真实现或 SQLDBC 路线), ctrlserv* (XSERVER 族), a101PacketError (PascalWrapper), e38/e92/vabort 输出桩。
**下一阶段 (M2d)**: DBM 用户初始化 (db_state 静默 = DBM,DBM 用户不存在 — 安装期 dbmsrv 用户文件引导), 或 sqlxserv* 真实现打通 dbmsrv→kernel。

# ★★★ M2b 里程碑 (迭代 93 终): cons 客户端打通运行中内核 — 真实状态转储 ★★★

**实测输出 (kernel 运行中, cons TESTDB sh all)**:
```
SERVERDB: TESTDB
T1  Timer Running | T21 Utility | 20 Tasks 'Connect wait'
Special Threads: COORDINATOR/CONSOLE/TIMER/REQUESTOR/DEV0
UKT1(TI) UKT2(AL,TW,2*DW,1*GC,2*EV,2*BUP,10*SV,20*US) UKT3(UT)
```
cons 经 shm 挂接读取 kgs 真实任务/队列/IO 状态 — **诊断通道端到端打通**。
**构建路径**: link_cons_direct (显式 TU+profile) + chase 收敛 (12 顽固符号) + 终链 shim (cons_kernel_fns: sql60kc_msg/sqldbgwrite/vabort/e38_*/eo92Print*/RTESys_AtomicModifyInt8/e92_*; cons_buildnumber: RTEBuildNumber/XConsBuildNumber/en81_dbname/en88/htons 族; cons_kgs: kgs 指针; cons_singletons: RTE_IGlobal)。
**关键修复**: ① P46 compile_tu 共享列表原地 += 泄漏 (lzu 的 KERNEL_LZU 污染后续 TU → veo420 ping-only 幽灵); ② ven23/42/43 符号在 #ifdef SOCKETS 内 → 'cons' profile; ③ veo131 wprintf 撞 glibc + 前置声明在不生效守卫内; ④ SAPDB_Blanks vtable 弱符号不拉归档成员 → SAPDB_OStream.o 显式入链; ⑤ -z now 绑定 (ignore-all 的 PLT 惰性炸弹); ⑥ 入口裁决: ven931 的 start|stop c_main 误赢 → direct 对象显式前置。
**遗留**: e38_dbstate_name 映射表粗糙 (显示 STATE?), Kernel Version 空 (build number), eo92 统计为客户端桩。
**下一阶段 (M2c)**: dbmcli → dbmsrv → kernel 管理链 (dbmcli 419 undefined 中 chase 产物家族应已大减 — 重跑评估); 或 SQLDBC 直连。

# ★★★ M2b (迭代 93): 客户端构建 — cons 先行, 工具链三坑 ★★★

**linkobj 污染警告**: client-profile 编译与 kernel-profile 共用 /tmp/opencode/linkobj (compile_tu 单一 OBJ_NEW) — cons 轮已覆盖 en_ven51/53/60/70 等 kernel TU 对象。**下次内核重链前必须从 /tmp/opencode/arch_kernel/*.a 恢复** (归档保存最后内核链接的正确对象)。
**cons (XCons 诊断客户端) 三坑**: ① RTECons_* 直读 KGS 布局 → 需 SAP `-k` 变体 = **lzu profile** (-DKERNEL_LZU → geo50_0.h 自定义 KERNEL, 结构类型可见不链接内核), 仅这 3 个 TU 用, 全局用会雪崩; ② kgs 符号 = shim TU 定义 (/tmp/opencode/shims/cons_kgs.c, 客户端 shm 挂接后自赋值); ③ chase 的 kgs 过滤只豁免 RTECons_* — 豁免过宽会把 ven51/ven53/ven70 内核 TU 字符串匹配拉进链接 → undefined 25→500 雪崩。
**dbmcli 419 undefined 家族**: precompiler-a 35 (源不在 OSS 树, SAP 二进制 SDK 专属), liveCache-LVC 25, b01/bd2/g01/k5x 内核家族 ~300 (chase 级联产物, 修正过滤后应大减), RTE 4。等 cons 走通后重评。

# ★★★ M2 里程碑达成 (迭代 92 终): 内核稳态运行, UKT 全活, T1 启动, 等待客户端 ★★★

**验证 (gdb attach 线程栈, 运行 4 分钟)**:
- 主线程: sqlwaitsem ← en81_WaitForTermination ← en81RunKernel ← en81_kernel_main (正常终止等待)
- 线程 2: futex cond wait; 线程 3: read(fd=9) — 通讯管道监听; 线程 4-6: semtimedop — UKT 调度器正常睡眠
- knldiag: TASKING UKT3 started → **Task T1 started** → COMMUNIC UKT2/UKT3 big comseg attached
- timeout 90 全程无 abort (rc=124 = 被外层 timeout 杀死); knldiag 2MB 全真实日志
**遗留小错**: DIAGHIST RTEDiag_CreateDirectory '/TESTDB_<ts>' ENOTDIR — DIAGHISTORYPATH 参数未设 (非阻塞)。
**下一阶段 (M2b)**: 客户端连接 — dbmcli/sqlcli 未构建 (M1 仅内核); 需构建 C 客户端或写最小 XConn/IPC 驱动器; 然后 db_admin/db_state 与 SQL 会话。

# ★★★ M2 迭代 92 续 — XParam hash 加载失步病根修复 (P45), 参数校验链突破 ★★★

**核心病根 (P45)**: RTEConf_Parameter::InterpretBinaryData → ReadStringFromBinaryData 对**空字符串值**有 do-while 越界读 — 值为 `\0` 时第一次读即得 NUL, do-while 仍无条件再读一字节, 把下一条记录的名字整个吃进当前值 → 解析失步, 该记录之后全部参数丢失。此前 CONTROLUSERID 等 "not found" abort 全是它的下游症状。修复: 参数文件**禁止空字符串值** (用单空格), CONTROLPASSWORD 用 0x44 crypt 类型 (int[6] 24B 零值)。
**插桩方法**: gdb 跨 fork 跟踪失效 (watchdog→kernel 孙进程不可达) → 改走 cc_shadow 源插桩 (vconf_param_get_string 写 /tmp/opencode/dbg_param.log) + descinc.compile_tu 单 TU 重编译 + link_kernel.py 重链。**实测**: vgg01 查询名 len=13 无填充; Access::GetString 内联走 **GetReference** (hash 记录内部指针)。
**参数语义**: FORMATTING_MODE ∈ {A,P,S}; SESSION/REQUEST_TIMEOUT ∈ [30,86400]; CONTROLUSERID ≠ bsp_c64(64空格) → 'CONTROL'; vgg01 读 81 个 csp11 参数 (按 ID TYPE 注释批量自动建记录)。**XParam 计数字段映射**: ulMaxUser←MAXUSERTASKS, ulMaxDataWriter←**MAXPAGER** (非 MAXDATAWRITER!), ulMaxBackupTasks←_MAX_BACKUP_TASKS, ulMaxServer←MAXSERVERTASKS, GC←_MAXGARBAGE_COLL, EV←_MAXEVENTTASKS, stack←_MAXTASK_STACK — 必须与 _TASKCLUSTER_01 计数一致, 否则 eo70_GetNumberOfTasks 分配 TCB 数 < 插入数 → en70_InsertTask 越界。

# ★★★ M2 迭代 92 续 — en70_InsertTask 深入分析 ★★★

**InsertTask 6th call tcb=NULL 根因候选**: (1) UKT 任务队列链 (*stcb) 有环/野指针 → 链走无限或踩空; (2) KGS TCB 数组链接不完整 — e70_init_kgs 的链接循环只链部分 TCB; (3) eo70k cluster 解析后 pThrdInfo 任务分配与 TCB 数组顺序不一致。**调试入口**: gdb break *&en70_InsertTask, ignore N 次, 打印每次 args (rdi=tcb, rsi=type, rdx=stack, rcx=pcb, r8=count); 前 5 次正常 (T1=type11, stack=102400), 第 6 次 rdi=0。**附带确认**: eo70_GetNumberOfTasks = 4+DW+EV+GC+BUP+US+SV = 36+ (≥ cluster 31) — 总数足够。

★ M2 迭代 92 续 ★

TASKCLUSTER=TI;20*US;1*AL,1*TW,2*DW,1*SV,1*UT,1*EV,1*GC,1*BUP 解析通过。当前 SIGSEGV: en70_InsertTask 第 6 次调用 tcb=NULL (rdi=0) — TCB 链在 pLastTaskCtrl 提前耗尽。原因: e70_init_kgs 的 KGS 内存布局 tot_size 用 eo70_GetNumberOfTasks(XParam 字段) 计算 TCB 数, 而 insert 循环用 pCluInfo 的实际任务数 — 两处计数不一致 (US=20 vs 实际分配)。下一步: (a) 对比 eo70_GetNumberOfTasks 与 cluster 实际任务总数; (b) 检查 kgs_number_of_tasks 计算是否含 special tasks (TI/UT/EV/GC) + US + SV + DW;
(c) 参考 SAP 默认参数集 (xparam defaults in RTEConf_InitParam 或 param file put defaults)。

★ M2 迭代 92 续 ★

**XParam 参数文件 V03 格式二进制记录 bug 修复**: 生成器多写一个 \0 导致全部记录错位 (name\0 消费后, 第二个 \0 被 CheckVarTaskCnt 当 flag), 正确格式 = name\0 flag\0 type value。TASKCLUSTER 语法逆向 (ven70 eo70k_AnalyzeTaskcluster): 每变长任务类型首次出现必须 N*TYPES (数量* 类型, '20*US'), ';' = 新 UKT, ',' = 同 UKT; TI/AL/TW/SV/UT/EV/GC/BUP 为必需类型令牌 (缺 AL/TW → 11145)。当前 cluster: TI;20*US;1*AL,1*TW,2*DW,1*SV,1*UT,1*EV,1*GC,1*BUP → 解析通过 (Total UKT 2, US UKT 1) 但随后 SIGSEGV (20 任务挤 1 UKT 的栈/资源分配, 或其他参数缺失)。

**教训**: 转换后的 XParam 全量参数文件不可用 — 只写内核启动必需的最小参数集, 其余走 RTEConf_InitParam 默认值。

★ M2 迭代 92 续 ★

**gdb 观测**: RTEConf_ParameterAccess::GetInteger 的 75 次调用中 name 参数全为空字符串 — 说明调用方传入的 conf_param_name 指针内容在进入 Access::GetInteger 时已被清空/损坏 (vgg01 的 csp11_* 常量是 32 字节空格填充名, 传给 Access::GetInteger 后被 NameCompare/前缀剥离逻辑或 Record 查找破坏)。**头号嫌疑**: RTEConf_Parameter::GetInteger→GetTypeAndValueDirect 直接读文件(ReadOldStyleXParamRecord 86B 记录), 而文件是 V03 流式格式 → 记录流与 86B 假设错位。kernel 的 Param 读可能需要 'old-style' 参数文件 (86B 定长记录: name[18] + type[1]@21 + value[64]@22) 或 MakeSureParamFileIsInNewFormat 转换。

**验证手段已备**: gdb bp RTEConf_ParameterAccess::GetInteger (mangled _ZN23RTEConf_ParameterAccess10GetIntegerEPKhRlR20SAPDBErr_MessageList), x/s name → 空。

★ M2 迭代 92 续 ★

**新增跑通**: RTEConf 参数表全量分析 (75 参数) → RTEConf_AllocDevspDescr 卷描述 → eo70k_AnalyzeTaskcluster (P44 修 NULL 解引用 → TCLUSTER ONETOONE 54 UKT) → e70_init_kgs (shm attach 8.4MB) → UKT 线程创建 (UKT1-54 started) → COMMUNIC big comseg 逐 UKT attach → en81_kernel_main 主循环启动。

**当前停止点**: g01refresh_param (vgg01.cpp:1675, vak37 调用) → 某参数类型/值校验失败 → gg01error_abort (msg_text 垃圾 = gg01errtest_abort 收到空 errList 的 Message()) → vabort → dump_rte (/db2/pgm/cons 不存在, sh 语法错) → EN81 关闭序列 rc=2。
**注意**: gdb-follow-child 下子进程正常退出 (时序差); 直接运行时 GROUP-KILL 由 watchdog (ven81:633)。REQUIRED params 已补: MAXVOLUMES(=512)/MAXDATAVOLUMES/MAXLOGVOLUMES/_KERNELDUMPFILE/_KERNELTRACEFILE/KERNELTRACESIZE/RUNDIRECTORY/_SERVERDB_FOR_SAP/INSTANCE_TYPE(OLTP)。

下一步: (a) gdb 断点 gg01errtest_abort 抓 errtext 内容确定失败参数名; (b) 或 dump_rte 前置: /db2/pgm/cons (x_cons 显示工具) 编译以备; (c) vgc18/vcn20 的默认参数集参照 (xparam defaults)。

★ M2 启动 (迭代 92) ★

**已跑通**: 静态构造 → main → 参数解析 (二进制参数文件格式完全复原并生成器化) → maxdb.conf 注册表 + /etc/opt/sapdb [Globals] IndepData/IndepPrograms → DBROOT 环境变量 → IPC 目录/锁文件/shmget (8.4MB KGS 段 + 16MB 附加段) → knldiag 诊断日志系统 (25k+ 行真实启动日志: TCLUSTER ONETOONE/UKT 54/任务类型统计/环境转储/参数全量转储) → 崩溃处理器 SIGSEGV 捕获+回写 knldiag。

**参数文件格式 (V03 复原)**: 86B 头 (SAPDB_XPARAM_FILE_03RW + crash flag + maxNameLen 32 + maxStringLen 256) + [name\0\0 + updateOnline byte + type byte (0x11 Int8/0x33 string) + value] × N + 0x1b end marker。生成器脚本已嵌入本记录 (P43 时代 python 片段, 见 git 历史)。

**当前 rc=2 点**: en60_OpenOp3Msg → FillFile → reopen knldiag 失败 (ven60.c:979 return 2)。轮转序列: unlink knldiag.old → link knldiag→.old → unlink knldiag → open 成功 (=3) → FillFile 2MB 写入 → 失败原因待查 (ulDiagSize 解析值/KERNELDIAGSIZE Int8→ULONG 溢出?)。注: gdb 下时序变化可跳过该错, 直接运行必现。

**附带发现**: (1) ven22/ven60/veo60k 三文件大段同体 — SAP 源复制; (2) XParam 字段定长 (C44/C48) 要求参数值 ≤ 字段长, 过长路径触发 CopyStringOutOfValueRecord 失败; (3) DBROOT 环境变量决定全部路径; (4) /etc/opt/sapdb [Globals] 与 /etc/maxdb/maxdb.conf 双注册表。

★ M1 达成 (迭代 91 终) ★

`./kernel testdb` 实际运行: 参数解析 → RTE IPC 初始化 (真实 mkdir /usr/spool/sql/pipe) → 干净退出 rc=1 (需完整运行时环境: DBROOT/实例目录/配置考古)。静态构造崩溃 (Kernel_Version NULL CompactVersionString) 已修: **P42** PERSINFO:COMMA_FORMATED 占位落值 '7, 5, 0, 0' (src 侧 + replay 脚本) + **ph_sub 陈旧副本清除** (-I 序 ph_sub 先于 cc_shadow, 其 Kernel_Version(0) 覆盖镜像修复 — include 'KernelCommon/...' 路径前缀解析命中 ph_sub)。

★★★ M1 达成 (迭代 91 终) ★★★

**内核二进制链接成功**: `/tmp/opencode/kernel` — ELF 64-bit x86-64 PIE, **14,030,624 字节 (14MB), 12,005 个函数, main + kgs (内核全局段) 齐备**, FINAL rc=0 undefined=0。二进制可执行 (动态加载/静态初始化运行), 首个 M2 崩点: Kernel_Version::Kernel_Version 静态构造期 SIGSEGV (M2 首项)。

**收尾三修**: P40 -fcommon (SAP 时代 GCC common 合并语义; sp81CodePage 三重 .bss 定义; veo07/ven50 等 80 TU 重编), PascalMoveClient 排除出池 (客户端 TU), P41/P41b ven22 重名函数宏重命名 (ven22 与 ven60/veo60k 大段同体 — SAP 源复制; 保留 en22MessageOutputCall), P38 过程声明段循环 (CONST/TYPE/LABEL 任意序 + VAR 后续段), P38c 短常量 (<3字符) 不入全局宏表 (vpa07wc/vpc32c/vin59 的 CONST t 毒化 _rename → vkb71 16 符号回归), P37c 访问器 () 后处理限定 vak664 (91g 79 模块回归教训: 通用后处理伤 plain-field 头模块 — 一次性行动必须全量 batch 验证), P39 vak543c_shim (.cod 是原生 C), 词法器补 %/!。

**最后 4 符号**: vak664 (a664*) — 16 个编译错误全数闭合 (多目标 WITH 误宿主/嵌套 RECORD 头侧修正/访问器 ()/源级限定)。零损失: VDN 338/413 零错, 91h→91i 零丢失。

迭代 91 战果: **P31 过程级 TYPE 段缺失** = 静默丢体根因 (ak13modify_default: CONST+TYPE+VAR 序列在 TYPE 处 accept 失败 → 整过程按 forward 丢弃, 零错误计数掩盖)。修复链: P31 mod_type 复用 (自跳 TYPE) → 首次发射暴露 13 错 (枚举 INC/局部枚举赋值 memcpy) → P31b 枚举 FOR 循环计数器 (_enum_typedef_names) 一修覆盖 vak20/vak23/vak262/vkb79; P31d 局部枚举赋值直 = (vsp82 sign_type); P33 vsp41 局部 zoned_type 重命名 z41* (撞 vsp40.h 枚举); P34 vxt08/vxt07 过程局部 record 全局计数器重命名 (28+3 个同名 t_action/t_entry) → vxt07/vxt08 零错, xt08×31+x07×4+x08×3 = **38 符号闭合**。-D_REENTRANT 入 DEFS_BASE — **空对象零错误静默病** (veo07.c 整文件包在 _REENTRANT 守卫里) → 39 个线程族符号 (sqlbeginthread/createsem/mutex 族)。P28b Saprouter 串解析 3 符号 (venishim, 自检通过); P32 ven55shim (semsnd/semrcv struct sembuf 全局 + vbegexcl func_ptr 派发 + sql12a_argas 桩 — ven12a 是 i386 栈走查 asm 不可移植); vgg942 (Log_Types.hpp prepend) 9 符号; veo12/ven22/WAHTTP_Memory/ven34 入池; vsp35c 补 s35add_addr1。**零损失协议实测**: batch91 丢 9 → P31b/d 修复后 batch91b **336 零错零损失** (gain vak20/23/262/51/79/41/82/07/08)。迭代 90 战果 (M1 冲刺): 真实 undefined **162→130** (链接迭代 31-35, chase 全禁后 round 0 = 真值)。闭合: s30 族 9 (P24 vsp32c, vsp32a ALPHA asm 语义逐条复原+自检), g10 族 45 (P25 vgg10c.c — vgg10c.h 自含实现头, 快照缺 .c), s35 族 8 (P26 vsp35c — VSP35 Pointer-Arithmetik, 快照缺模块; s35func_ptr 调用点 ptoc 缺陷[传函数地址→被翻成调用]记 M2 债, 修在 batchgen 后处理), COM/GUID 7 (P27 veo38c — liveCache iid 需显式 extern 保外链), NI 层 18 (P28 venishim — 真实 BSD socket, SAP_UC=unsigned short 按 veo40 的 SAPwithUNICODE 链, 头侧原型验证 ABI; NI 库源码快照缺席), s100buildnumber 2 (P29 — vmake 生成 TU 缺席), sqlf/sqla/sqlt/sql04/sql13/sql21/Ni/kgs 层 (ven02/03/07/13/21/41/42/43/55/70/74/92/96/930/veo03/06/21/40 全编译入池), linkobj 并入全池, -lncurses。vak13 P30 外科修复 (ak13primary_key 尾段 9 处源级限定裸名 — 多目标 WITH 解析缺口), vak13 零错回归 (VDN 336/413), a13×7 闭合。剩余 130 = 115 个 VDN 深修残族 (最大 a16×7=vak16 49 错, x07×4, a664×3, eo40×3=eo40NiExtract*SaprouterSring, ak12/20/28/42/260/262/361/660/722/723, kb38/51/63/71/78/79, k66/k721) + 翻译器**静默丢体**新病: ak13modify_default (decl+call 在, body 丢 — 零错误计数掩盖, 查 gen 日志)。迭代 90 进展: P18-P27 补丁 + 三重实现 TU 全闭合 C 支撑层: P18 gos00k winsock→UNIX 网络头; P19-P22 gos00.h Windows-surface shim (CHAR 走 _CHAR 守卫=gen00.h 同款 unsigned char; DWORD/PVOID/HANDLE/VOID/APIRET/PULONG/HKEY/opaque 族; C40C char 基族; EXCEPTION_RECORD/APIRET/OS2 块/_WIN32 守卫; P23 sql57k Windows 原型守卫) → veo15.cpp (spec) 编译闭合, 补丁重放幂等 (applied 0)。P24 vsp32c.c (s30cmp/lcm/map 9 符号, 语义逐条取自 vsp32a ALPHA asm, 自检通过); P25 vgg10c.c (g10 家族 45 符号, vgg10c.h 自含实现头, 快照缺 .c 主体); P26 vsp35c.c (VSP35 Pointer-Arithmetik 8 符号, 快照缺模块, 语义=名字: 指针算术/比较/func_ptr 整数中转/op_case 派发, 自检通过; s35func_ptr 调用点 ptoc 缺陷—传函数变成调用—记 M2 债, 修在 batchgen 后处理); P27 veo38c.cpp (COM GUID 定义 TU=uuid.lib 等价 + sql38CoGetClassObject/VdcomCall 失败桩, liveCache iid 需显式 extern 保外链)。linkobj 并入全池 (3 池); ncurses 入 syslib。ven02/03/07/13/ven41/43/ven55/70/74/92/96/930/veo06/veo21/veo40 全编译入池 (sqlf/sqla/sqlt/sql04/sql13/sql21/Ni/s100/kgs 层闭合)。chase 全禁 (round 0 = 真实缺口): 162→216(池扩张暴露 sql04/ncurses 层)→闭合中。迭代 88 里程碑 (M1 临界): **三池全量入链后真实 undefined = 100 个符号** (632 是 chase 候选编译的调用点噪音)。追逐已禁用 (净负效应)。剩余 100 符号 = ~25 个定义 TU 的编译闭合: IFR 运行时族 (TraceStream/Packet/GetTrace ~23), eo 模块 (eo40/eo44/eo92/eo15 winsock ~9), s30/s35 ptoc 支撑函数 (仅 i386 asm 存在 — 需 C 重实现 ~11), s100buildnumber/s100 (build info 生成 4), sql34/sql38 (COM 4), DBMCli_Database 1, OMS_Globals 2, RTE_DBRegister 2。M1 = 这 25 个 TU 的编译闭合, 预计 **2-4 个会话**。**迭代 87 进展**: legacy_obj clean 对象全量入池 → cn90 族 30 符号 + DBMCli_String 族全闭合, legacy 自身依赖闭包暴露 (真实 undefined 228: PIn_RequestWriter×12/sql23×8/a13×7/a16×7/s35×6/eo44×5/s30×5...)。 chase 预算 120。**迭代 86 修正 (重要)**: ld stderr 完整转储后发现真实 undefined = **189** (此前 462 是 demangle 截断正则的重复计数假象 — 多参数符号按空格截断成多个假条目)。189 个按 ~25 族分布 (DBMCli 17、tin110 12、IFR/tcn/tni 协议层 ~20、eo15 winsock 9、GUID/IID 5、SQL_Statement 等)。M1 剩余 = 每族定义 TU 的编译闭合, 可枚举可收敛。**迭代 85 进展**: undefined 462 (chase 深化后拉入 cn90×40/vin110×13/DBMCli/DBMSrv/IFR 协议层等新候选源 — descinc TU_DEFS_MAP 补 CppSQL 族 SQLCLS_IMPL+OMS_IMPLEMENTATION 同步)。cn90 族 40 符号已修 (_VSP009C + gsp09 prepend, 本轮验证)。**迭代 84 进展**: CppSQL 族 (SQL_/SQL_SessionContext/SQL_Statement) 的访问控制错误已由 SQLCLS_IMPL TU_DEFS 闭合, 剩余 = OmsObjectId 双定义考古 (livecachetypes shim 的 OmsTypeOid 基类 vs OMS_Oid.hpp 的完整类, include 序决定成员可见性)。**迭代 82 终值**: undefined **423** (追逐深化后的真实闭合面 — chase 重构修复了'候选从未编译'的结构 bug, 每轮 120 符号预算) — compile_fail 131 TU (DBMCli/IFR/WebAgent/XML/Registry 等客户端-服务协议层各族)。**top 族**: tin110_×13 (vin110)、cn32×11 (vcn32)、DBMCli_String×9、IFR_TraceStream×9、cn85×9、eo15×9 (winsock)。VDN 零错误 **335/413**; SAP C++ 173/173; C 层 375/586。**迭代 81 终值**: undefined **309** (547→318→309)、VDN **335/413**、SAP C++ 173/173、C 层 375/586。**追 new 根因**: cc_shadow 根目录 8 个无守卫影子头遮蔽子目录真本 (迭代 70 同款问题复发, 写入者 = concom_file 无 mtime 检查的无条件重写) — 全部删除; P12 守卫打到 src 源文件 (git 可追踪, 镜像重建不再丢)。**迭代 81 突破**: 解析失步族根因修复 — `x in ( SET )` 括号裹集合: chain 起点在 '(' 把括号当链文本, sset 位置错乱 → 深度 -1 → THEN 停止符失效 → 整模块原文倾倒; 修复 = 剥括号 + 闭合括号 pending 精确消费。vak685 72→0、vin07 500→2、vin19 383→102 (残余 = lc_global 集合字段类型登记)。**剩余 318 构成 (追逐实测)**: VDN 深修符号面 — vak13 (a13*×9)、vak16 (a16*×6)、vin07/vak685 (a685*/解析失步)、vin19、vin41、kb51×11、sp81×10、ak361×4、gg941×4、vak662/681/682/683/684/690 (~6)、a15/a23/a260 残余；SAP C++ 支撑件 — gg06×40 (✅vgg06 已修, 下轮闭合)、PIn_Part×7 (Parser 输入类)、SQL_Statement×5/SQL_SessionContext×3 (SQL 类)、cn90×20 (✅本轮已修)、cn52/54、GUID/IID×5 (COM GUID 定义 TU)、OMS_Globals、RTE_GetSpeed、sp77encoding×3/sp100_×3/s100buildnumber×2/s30cmp×3/sql36×2/g11×2/gg90×3/k51×3；veo15×9 (winsock, 疑 cut)。**追逐池实测**: chase 编译尝试 ~931 次 VDN gen (含失败模块), pre-compile 499/500 (仅 veo15 失败)。
  - **迭代 79**: **vak06 收尾 + 串宏注释 + SAP 原型机制门控落地 (330→333/413, syms 10564→10738)**——① **括号组折叠收尾** (vak06 1→0): 折叠形态实为 3-part `(' ', '* X', ')')` (首版写 4-part 永不匹配), 折叠后 j2 回扫一位让前驱 `&` 组合 (`&(* x)`), 链类型贯通后 vkb39 式引用 cast 正常发射 `(tsp00_MoveObjPtr)(&(*part_ptr))`。② **defines_str 正则容行尾注释** (vpr01e 1→0): `#define cpr_ghatzelcheck "Hatzel-Check" /* ... */` 的注释让 `(".*")\s*$` 失配 → _macro_str None → rawAssign 没发; 附带 **OLDPASCALSTRING_VAR_MSP00 宏成员登记类型** (sqlext 此前空类型)。③ **定义跟随 SAP 原型机制落地 (门控)** (vkb71 2→0): _hdr_proto_params (原型参数 typ/name 对) + gen_c 后处理重写冲突定义签名 + 体内 `* void形参` 剥解引用 + translate_module 的 sap_param_types 形参类型覆盖 (typ2 剥 & 入 var_types, wrap 的引用 cast 才有据)。**教训 (全量回守 41 模块大回归)**: 盲目 swap 让体内类型失配 (set/串判定按 Pascal 类型), 现以 CONFIRMED_SWAP_PROCS 确认清单门控 (kb51IsObjTransUsed/k71inv_col_select/k71join_comparison, 体已逐模块验证), 未清单调用侧不受影响。④ concom 多值 in 尾逗号与 &end 的后续: vpc11/vpc15/vpr15 连带清零已在迭代 78 计入。**度量**: 0 错误 330→**333**/413 (+3: vak06/vpr01e/vkb71, 零回归), syms 10564→**10738**。**未闭合**: vkb51 1 (kb50IsValidCollisionEntry 调用点 Oid 的 tkb05/tgg92 双类型 — _wrap_arg 孤立复现发 cast 而真实上下文不发, wrap 进入路径待查); vak685/vin07 解析失步族 (~230 错) 仍搁置。**近零池**: vin57 1 / vkb51 1 / vin52 9 (保留项) + vkb51 已出近零池。
  - **迭代 78**: **concom 两个长线 bug + 近零前沿清零 6 模块 (325→330/413, syms 10445→10564)**——① **cc_eval 多值 in 列表的尾逗号** (长线): `$OS in [ UNIX, OS2, WIN32 ]` 空白切分留尾逗号 → 恒 False → 此类分支**全部被静默剥离** (vpc16 的 cr_code/lf_code 过程 CONST 消失); 改逗号切分。② **concom_text 不认 `&end` 终结符**: SAP concom 有 &endif / &end 两种变体 (vpc14 混用), 只认 endif 时 &end 不弹栈 → 后续块在失衡深度上误判; 接受 `end\b`。③ **按模块 concom 变量白名单** CC_VARS_EXTRA = {'vpc14': {'PREPSTMT': 'YES'}} — 证据 = SAP 自身 C 孪生 vpc14Fetch.c 第 42 行 #define PREPSTMT (PREPSTMT-OFF 变体引用了只在该变体声明的变量, Pascal 侧不可能这样编译)。④ **匿名枚举撞名改名隔离** (vpc10): 撞头 enumc 的局部枚举值 (sw_normal) 此前被丢弃 → case 标签取头里的不同值 → duplicate case; 改为 `_l` 后缀改名 + chain 引用侧同步 (解析期登记, 发射期才填表曾致引用侧漏改)。⑤ **_str_compare 括号组折叠** (vpc16: `(chain)` 独立括号 part 让比较守卫看到 ')' 而非链 → '[' 守卫失效误发 rawCompare/`()` 误加; char 转换看不见链尾 ']'): ( X ) / (* X) / (& X) / &(...) 四种折叠 + c1 守卫剥包括号。⑥ **call^ [idx] 与 call^.fld** (vkb71): parse_expr 的 call 分支断裂链 — ^ 丢弃致 `.eop_out` 丢 `->`/`()`; 现按 proc_rets (ptoc.h 宏首 cast + .def FUNCTION 返回类型, 新增 _ptoc_macro_rets 扫描) 判 accessor 发 `->fld()`; ptoc 指针宏调用的 `[i]`/`^[i]` 是字节访问 → `((char *)call)[i]` (s35add_moveobj_ptr/s35inc_st); 旧名别名 tgg_st_entry_addr/tsp_moveobj_ptr 入 _TYPE_ALIASES。⑦ **词法器补孤立反斜杠** (vpr00 回归回守): `&end` 修复激活的 vpr00 块含 `'\'` (反斜杠字符字面量), str 正则不接受 → GEN 异常; hex 转义优先 + 裸 `\` 兜底。⑧ **异类指针比较守卫细化** (vak28 零回归): `&`/`(&` 前缀是指针值放行 cast, `*`/`(*` 是解引用对象值维持排除 (迭代 63 的一刀切收窄); 括号组折叠让守卫看见 `&(...)` 整体形状。**度量**: 0 错误 325→**330**/413 (+6 新清零: vpc10/vpc11/vpc14/vpc15/vpc16/vpr15 — 后三个是 ①② 的连带, 零丢失), syms 10445→**10564**。**回归 1**: vak06 1 错 — `&end` 修复激活的新代码 `&(*part_ptr) == a_data_ptr` 异类指针比较缺 cast; 根因半途: 括号组折叠已让守卫看见 `&(...)` 形状 (guard 放行 & 前缀), 链类型在真实上下文仍断 (孤立复现正常), 下轮续。**近零池**: vak06 1 (上述) + vin57 1 / vkb51 1 (SAP 原型族) + vpr01e 1 / vkb71 2 (SAP 原型族) + vin52 9 (泄漏 guard)。
  - **迭代 77**: **gak00 缺型 + P12 C 兼容头守卫 + 过程类型参数三族清零 12 模块 (313→325/413, syms 10398→10445, 零回归)**——① **VDN_PREPEND_INCLUDES 扩容** (vkb05/61/71/75, 转换缓存族 176 错): tak00_colinfo_ptr/cak00_maxsources/tak00_PrivilegeSet 定义在 gak00.h, desc inc= (Pascal 语义) 不给 C++ TU; vkb05 另需 ggg92.h (hkb51.h 用 tgg92_KernelOid)。vkb05/61/75 清零, vkb71 残 6 (混合: s35inc_st 返回指针的 `.` 访问 + k71 双 SAP 原型冲突, 留后续)。② **工件补丁 P12** (vpc 族 ~11 模块 × ~16 错): vsp00c.h / vsp001c.h (cc_shadow + genhdr 四副本) 的 C 基类型/tsp1_* struct 定义体挂 `#if !defined(__cplusplus)` — 与 gsp00.h/vsp001.h 的 C++ 定义不可调和 (两个编译世界的替身定义, SAP 自己从不混用); C++ TU 用 gsp00 侧, C TU 不受影响。vpc00/0013c/00c/10c/11bc/11c/14c/15c 八个清零; vpc14b 100→4。③ **过程类型参数 (回调) 机制** (vpc14b 4→0): `PROCEDURE next_symbol (VAR p1: ...; p3: integer)` 形参此前被参数循环吞掉 (内层参数错当过程参数, 真实形参 apc 全丢) — read_type 识别过程类型 → `void (*__FPNAME__)(...)` (引用形态内层参数), _decl 替换名字占位, 参数循环专用分支取形参名; genvdnc 侧 _split_params 括号深度感知切分 + pascal_params_to_c/_one_param 的函数指针映射 + use-sig 正则单层括号嵌套 + 包装器对 `(*` 形参跳过裸名实参 (函数名隐式衰减)。④ **_def_sigs 属主接口索引** (next_symbol 只在形式参数位出现, 本模块 .use 无声明文本 → extern 无出处): 扫全部 work/*.def 的 Define 段, merged_sigs 只补缺不覆盖 (def 覆盖曾致 p05up2casebuf 的 buffer 取址误判), 被引用的属主过程按 .def 签名补发 extern。⑤ **_def_sigs 的 g5 修正** (vin59 回归回守): group(1) 是名字不是关键字, `m.group(1)=='FUNCTION'` 恒假 → FUNCTION 全发 void → vin59 sqlininit 前向/定义返回类型冲突; 改 `m.group(5) or 'void'`。**度量**: 0 错误 313→**325**/413 (+12: vkb05/vkb61/vkb75/vpc00/vpc0013c/vpc00c/vpc10c/vpc11bc/vpc11c/vpc14c/vpc15c/vpc14b, 零回归), syms 10398→**10445**。**过程记录**: vak685/vin07 的跨过程原文倾倒 (解析失步族, ~230 错) 本轮诊断后搁置 — 孤立复现不成立, 需真实上下文专项; P12 首版反向 (typedef-注入守卫让 pc 族更糟 — *c 头是 include 链必需品, 冲突才是病根) 立即回滚; def-sigs 两处返工均为形态修正。**近零池**: vin57 1 / vin52 9 (泄漏 guard) + vkb51 1 (SAP 原型族) + vpc10 1 / vpc14 3 / vpc16 4 / vkb71 6 (新前沿)。
  - **迭代 76**: **错误带 16-45 整带清零 7 模块 (306→313/413, syms 10173→10398, 零回归)**——① **_norm_type 尾部 const 剥除** (vpr10 43→0, 共享根因): const 重载 accessor 的返回类型带 `const` 结尾 (`tpr_sqlld * const`, vpr00.h 的 `vtypep() const` 第二声明), _norm_type 只剥前导 → _deref_class 整段失败, 链类型从该跳起全盲 (`ldsp [i].descnew` 的 accessor `()` 丢失、字段类型全部查空)。② **fields_pure accessor 重分类** (①的伴生): `name ()` / `name () const` 结尾的行不可能是纯数据字段, 多行体 accessor 曾被误归 fields_pure → is_acc 排除丢 `()`; 现统一进 accessor_mem (幂等于既有 fields_pure -= accs 回守)。③ **chain idx 的指针→数组 typedef 判别** (vpr10 `ldsp [i]`): `_is_ptr` 短路分支区分两种形态 — 指针→数组 typedef (tpr_sqlspldptr→tpr_sqlspldarr*) 先解到数组名落元素提取; 普通类指针 (tak00_colinfo_ptr→columninfo*) 维持迭代 56 的指针身份。④ **SET OF <Enum 包装> 穿透** (vak642 36→0, vak544 20→0): 元素类型取包装模板的裸 _Enum、max 取 maxVal (SAP 惯例 tsp00_SmallSet<tak_changetype_Enum, ...>; read_type 与 mod_type 两处) — addElement 收裸枚举, 包装类的 operator EnumType 反向转换兜住 includes。⑤ **VDN_PREPEND_INCLUDES** (vkb73/74/720/721 各 25-28→0): desc inc= 是 Pascal 语义, vkb7x 包络族经 hak01→vak001 用 tsp1_* 类型而 C++ 定义在 vsp001.h (含 tak_param_spec_ptr ← tsp1_param_spec_list) — 按 descinc.TU_PREPEND_INCLUDES 模式加 4 条目。⑥ **集合差实参 S - [lits]** (vkb720 残 3→0): 实参位无 operator- → 临时集 delElement 逐元素 (_wrap_arg 与 _ptr_casts 双路, 后者的 `'()' in a` 兜底曾带着未翻译的 `- [x]` 包装 — g++ 当 lambda; 分支必须先于兜底; 首版误用 delSet — 它收集合, 字面量元素是 delElement)。**度量**: 0 错误 306→**313**/413 (+7: vpr10/vak642/vak544/vkb73/vkb74/vkb720/vkb721, 零回归), syms 10173→**10398**。**过程记录**: ① 的定位走插桩 (FLD 逐跳 cur_class) — 数据全对而链仍断, 现场 `tpr_sqlld * const` 直接暴露 _norm_type 盲点; ⑥ 三次返工均为形态修正 (delSet→delElement, 分支顺序), 非试错回滚。**近零池**: vin57 1 / vin52 9 (泄漏 guard) + vkb51 1 (SAP 原型族) 不变; 下一错误带 ≥16 的全部清空, 16 以下仅剩故意保留项。
  - **迭代 75**: **类型名归一化族清零 vin40/vsp10a/vsp32a (303→306/413, syms 10110→10173, 零回归)**——① **read_type 带符号匿名子界** (vin40 2→0): `text_sign : -1 .. +1` 的首 token `-` 此前被当类型名, 声明整体错位 (`- text_sign;` 孤儿语句); 现在消费到声明结束, 类型给 Int4。② **_canonical_type 类型名归一** (vsp10a 82→0, vsp32a 55→0, 连带 vkb51 无关): SAP Pascal basetypes 的 C++ 名与 .use 文本拼写不同 (`moveobject`/`takcachebuf`/`c_table`/`lcomp_result` → tsp00_MoveObj/TakCacheBuf/Ctable/LcompResult — 源树内无 Pascal 侧声明, ptocProto 靠 .typ 链解析而 VDN 线只见 .use 文本, 显式别名表) + **头文件 typedef 大小写不敏感回退** (int4→INT4, Pascal 语义) + **内建名短路** (char/integer/boolean/real 不被同名异大小写的头 typedef 劫持 — `fillchar : char` 曾被映射到某头的 CHAR=unsigned char) + **大小写命中穿透到 C++ 目标名** (int4→INT4→tsp00_Int4, INT4 所在头未必被 include); 应用点 = _c_param_type (extern 签名 + 过程参数) / read_type (局部与模块 VAR) / FUNCTION 返回类型 (sp10a24 : int4)。**度量**: 0 错误 303→**306**/413 (+3, 零回归), syms 10110→**10173**。**近零池现状**: vin57 1 / vin52 9 (泄漏 guard 承重, 迭代 65 决策) + vkb51 1 (SAP 原型族, 迭代 61 定性) — 快速池已耗尽, 下一个错误带 ≥16 (vak544 20, vkb721/vkb73/vkb74 25, vin10 27, vkb720 28, vak664 30)。
  - **迭代 74**: **环境重建 + 三族共享修复清零 vin05/vsp82/vxt03 (300→303/413, syms 10021→10110, 零回归)**——/tmp 再度全损后按迭代 65 配方复原: debext 重解包 (buildtools .deb, ptoc 二进制仅供对照, 管线只依赖 mfspl)、模块清单按 src 走重生成 (416, EXCLUDE 后 413)、genhdr 经 genall.py 重建 (409 ok / 7 fail, 失败者均为已知实现模块)、工件补丁 P1–P11 重打 (26 处幂等)、cc_shadow 由 descinc 导入时增量镜像。探针复现迭代 73 残留池精确 (vin05 1/vkb51 8/vsp82 10) 后开工。三族根因均为共享代码路径: ① **_fold_ranges 加链上下文豁免** (vin05 1→0): `sel [i].column .. sel [i].fend` 的区间界是 WITH 字段链, 折叠门把 `column .. sel` 并成单 token `column...sel`, 链前缀 hg. 在折叠边界丢失 → hi 界 `sel [i].fend` 未声明; 豁免条件 = 左界前驱是 `.` 或右界后继是 `.`/`[` (CASE 子界/SET OF/字面量区间均不受影响, 照常折叠)。② **_buf_arg 同类型左值直传** (vsp82 10→0): `tsp00_Buf&` 引用形参收同类型变量 `buf` 时原发 `(tsp00_Buf *)(&buf)` — 取址是指针右值, 绑不上引用; 同类型裸绑直传, 异型左值维持原路径。③ **read_type 匿名枚举局部** (vxt03 2→0, 连带 vkb51 8→7): `ReqKind : (tab_req, row_req, nil_req)` 此前类型落到 `(` 文本, 声明成垃圾 `( ReqKind;`; 现在值收集进 _ANON_ENUMS (按模块重置, worker 常驻不跨模块累积)、变量给 int、发射期过滤断头文件 enumc/本模块 const 冲突后发 `enum {...};`。④ **chain 基名大小写不敏感回退** (vkb51 8→7, Pascal 语义): 参数声明 `Tab` 使用点 `tab^` (SAP 源自身不一致) 精确拼写查 var_ptr 失败 → 裸名直出未声明; 回退按声明侧拼写引用, 类型/ptr 语义一并继承。⑤ **_chain_tail_type._elem 多跳指针解引用** (vsp82 残 1→0): `subcode_ptr^ [i] := @obj_ptr^[...]` 的元素类型是 `tsp8_subcode_ptr` (指针→数组名→tsp00_Array<E> 三跳), 原单跳 target 只是数组名提不出元素 → cast 发成整个数组指针类型 `tsp8_subcodes_ptr`; chain 的 `^`+`[` 分支同步把 cur_class 解到数组类型 (仅 ^ARRAY typedef 目标, 串/普通指针路径不变)。**vkb51 残 1 = kb51IsObjTransUsed 定义与 hkb51.h 原型冲突** (tgg00_OidSpace& vs tgg92_KernelOid&, 同尺寸不同型) — 迭代 61 定性搁置的"定义跟随 SAP 原型并适配函数体"族, 留专项。**度量**: 0 错误 300→**303**/413 (+3: vin05/vsp82/vxt03, 零回归), syms 10021→**10110**。**过程记录**: 首轮全量 297 被零丢失闭环拦截, HEAD 翻译器隔离复现 300 基线 + 六件套 (vak42/43/44/45/47/49) 隔离全零 → 定性为 prescan 并行竞态的冷启动形态 (环境重建后 work/ 首轮全量即预热), 预热后重跑 303 稳定复现两次; 残留近零池: vkb51 1 (SAP 原型族), vin40 2, vin52 9 / vin57 1 (泄漏 guard 承重, 迭代 65 决策)。
  - **迭代 73**: **vkb39 清零 (8→0, 300/413, syms 10021 破万) + 一次字段改名门的回归回守**——① **pascal_params_to_c 的 VAR 正则加 re.I**: `.use` 接口里混合大小写 `Var bPageIsDamaged` 不被 `(VAR\s+)?` 认出 → 'Var' 漏当参数名直出 (`boolean Var bPageIsDamaged`, vkb39 两条前向声明)。② **_wrap_arg 补引用 cast 对称分支**: 表达式位置的调用走 _wrap_arg, 它没有 _ptr_casts 的"左值类型≠引用形参→cast"分支 — `kb560IsValidIOSeq(wanted_lpno)` (tsp00_PageNo=int → tsp00_Uint4&=unsigned int&) 裸传不绑; 补齐后 vkb39 8→0。③ **字段改名门收窄 (回归回守)**: 首版"关键字字段若注册于 cur_class 则保持原名"让**真关键字** `int` (vut12/vxt05 的匿名变体记录字段, Pascal 合法) 的引用侧保留 `int` 而声明侧是 `int_p` → vut12/vxt05 回归 (丢 2); 修正: 真关键字任何情况都改名 (C++ 头不可能有真关键字字段名, 注册命中必是 Pascal 侧记录), 仅 exit/main/abs 这类 **libc 合法字段名** (vin05 help_global.exit) 在字段注册时保持原名。**度量**: 0 错误 291→**300**/413 (+9: 迭代 72 的 8 + vkb39, 零丢失), syms 9928→**10021**。**残留近零池**: vin05 1 (IN 区间界的 WITH 前缀丢失, 链边界), vkb51 8 (多族混合), vsp82 10 (Buf& ← 串实参绑定族), vin52 9 (泄漏 guard 承重)。**过程记录**: 首轮全量 298 (丢 vut12/vxt05) 被"逐模块 diff"闭环拦截并回守; 错误现场 (`ukind_map_int1 . int` vs 声明 `int_p`) 直接指出改名一致性缺失, 不是试错。
  - **迭代 72**: **近零池清零 8 个 (291→299/413, 零丢失): vta14/vin50/vin25/vin54/vin13/vxt07/vak562/vin32, syms 9669→9928**——① **vta14 (1→0)**: 宏串实参包装的 has_str 路径类型正则不剥 `&` (`tsp00_C8 &` 匹配不上 `tsp\d*_[Cc]\d+$`) → t09setpf1(term, c_pfkey_none) 裸传; 修: t0 剥 & 后匹配。连带 **_macro_str 补模块 CONST 裸宏名链递归** (c_pfkey_none = bsp_c8, mem[6] 存裸值非 #define 行, 原只认行形式)。② **vin50/vak562/vxt07 (区间集合字面量三形态)**: g++ 把未翻译 `[a..b]` 当 lambda——(a) `[lit] <= S` 子集: 原"区间不支持保持原文"→ 临时集 + subsetOf (vin50); (b) `x IN ([区间] * S)`: **合取直出** x∈区间 ∧ x∈S — 免临时免积 (SmallSet/Set 实例化不同无 operator*, 首版临时集方案因此回改; 区间在左/右侧时剥残留前导/尾随 `*`, 首版把 `( * S)` 误成解引用 `(*S)`); (c) `scan + [lit]` 实参: Set 无 operator+, _ptr_casts/_wrap_arg 临时集 addSet+addElement (vxt07); (d) 双字面量集合相等 `[a,b] == [c,d]`: 任一匹配按对配链 (vak562, 免类型推断)。③ **vin13 (7→0)**: IN 字面量链的区间元素检测只认折叠 `...` 不认带空格 `3 .. 8` → 原样直出; 统一 `re.split(r'\s*\.{2,3}\s*')`。④ **vin25/vin54/vin32**: ①③ 的连带收益。⑤ **vin57 6→1**: 区间∩S 跨实例拷贝循环合取化; 剩 1 错 = vin57.h 泄漏 guard (迭代 65 定性承重, 故意不修)。**度量**: 0 错误 291→**299**/413 (+8, 零丢失)。**过程记录**: 探针先行 (每形态先最小复现再改), 三次返工均为语义形态修正而非试错回滚 (临时集→合取、解引用误判→剥运算符)。
  - **迭代 71**: **vak10 清零专项 (21→0, 第 291 个 0 错误模块; undefined 最大户 a10 族 62 符号解锁)**——四个根因, 均为共享代码路径: ① **模块 ARRAY-of-RECORD 字段双键注册** (translate_module TYPE 段): chain 下标经 `_MOD_ARRAYS` 取到的 cur_class 是**元素结构体全文** (`struct { ... }`), 而字段注册键是 typedef 名 — 键不匹配让 `.pos` 这类**同时是枚举值的名字**落裸名分支丢点 (`used_blocks [1] pos`, 15 错主族); `len` 幸存仅因非枚举值。修: 注册进 {name, 结构体全文} 双键。② **过程级 const 先于局部发射** (append→insert(0)): `stack : ARRAY[1..c_max_stack_index]` 数组界引用本过程 CONST, 同名多值 (30/30/6) 分类为过程内 const 局部, 但追加在 locals_ 尾部晚于引用点 → c_max_stack_index not declared ×3 处。③ **头扫描识别 `typedef struct {...} name[N];`** (P10 形态): 名字进 typedefs 恢复 cpp 侧 `_type_body` 豁免 (迭代 70 试错一的"头侧修正为前提"补全 — P10 改了 typedef 形态, 扫描宏正则跟丢), 并把头侧成员按双键注册 (cpp 豁免后字段类型唯一出处=头扫描; `mblock_info.addr` 的赋值 cast 由此恢复)。④ **工件补丁 P11**: hak10.h 的 a10IncopyTableInit 原型给 VAR 参数 tableid 标了 const — 与 Pascal 源矛盾, C++ conflicting declaration; 定义侧为准, 去 const (src+cc_shadow 两副本)。**度量**: 0 错误 290→**291**/413 (+vak10, 零丢失), syms 9668→9669 口径下 union 9491→**9669** (+178)。**过程记录**: 首轮全量 285 (丢 vak42/43/44/45/47/49 六个) 被"逐模块 diff"闭环拦截 — 用 HEAD 翻译器隔离重建基线 (290/9491 精确复现) 后确认丢失为 **prescan 并行竞态** (迭代 47 已知 ±2 波动的放大形态: work/*.use 冷启动时 _global_sigs 半截), 非本轮修复; 预热 work 后重跑 291 零丢失。诊断工具: sys.settrace 锁定 chain 的 fld 门 (1375) 现场 cur_class=结构体全文, `_elem_class` 自指返回暴露 _MOD_ARRAYS 键路。
  - **迭代 70**: **链接阶段专项 (vak10 = undefined 最大户, 62 符号) + 两次试错回守**——① **vak10 45→21 错**: 根因 = genhdr/vak10.h (B2 C-EXTRACT 副本) 的 `typedef ARRAY_TYPE_MSP00 (tak10_mblock_info, tsp00_MoveObjPtr, 5)` 把 ARRAY-of-RECORD(addr/size/len)记成指针数组 → 链解析 elem=tsp00_Void* → 45 个 tsp00_Void 成员错。P10 扩展三处副本(src/cc_shadow/genhdr)替换为正确 `typedef struct {...} tak10_mblock_info[5]` → 字段注册贯通、点链恢复。剩余 21 错 = 上游解析失步族(CONST `c_max_stack_index` 丢失 → `stack` 数组界级联、used_blocks unnamed-struct→bool), 待单模块专项。② **试错一(已回滚)**: `_type_body` 的"自身 genhdr 副本豁免"(同名 typedef 不跳过)——约 250 个模块的自身 C-EXTRACT 副本全被解除跳过 → typedef 冲突全面爆发 **290→217 (丢 73)**, 立即回滚恢复 290; 教训: C-EXTRACT 头与 cpp 的同名 typedef 是共生而非冗余, 豁免必须以头侧修正为前提。③ **试错二(ven38a 回归捕获)**: 链接重建引入 legacycompile 后, 其**独立的旧版 concom 副本**(缺 &undef 处理)重写了已修复的 cc_shadow/en/ven38a.h → E1 回归。修: legacycompile 的 concom_text 委托 descinc(单一事实源) + CC_CTRL_RE 补 undef。连带发现并清除 **cc_shadow 根目录 12 个陈旧头**(ven38a/vgg10c/vpc30c 等, 旧镜像布局残留, 以 -I 首位遮蔽子目录正确副本)。④ **度量**: 0 错误 290/413 维持(零丢失), vak10 45→21。**过程记录**: 本迭代两次改动均触发全量回归, 均被"全量检查点+逐模块 diff"闭环拦截; 横切改动的验证顺序 = 先小样本探针, 再全量, 再动工具。
  - **迭代 69**: **链接阶段重建 + 内核链接首测定量**——/tmp 全损后链接池全量重建: parse_lnk kernel.shm(内核链接规格, 500 模块/20 组: KernelRunTime 165、bdlib 36、Logging 34、SQLManager 26、Converter 25...); realcompile 重编 SAPDB 现代层(172/173 clean, Data_Page.cpp 1 错 C4& 初始化 — B5 时 173 全过, 待查); legacycompile 重编 586 TU(364 clean / 222 错, 245 .o); link_kernel 主链接 **21 轮追逐**, VDN chase 命中 178 符号 → 懒编译 ~300 个 VDN TU 入池。**FINAL: rc=1, undefined=547, 无产物**(报告 /tmp/opencode/kernel_link_report.json)。undefined 家族: a10(62, 属主 vak10, 历史最大户)、gg999(50)、gg06(41, C/C++ 双头墙 — 迭代 42 定性)、kb560(38)、k51(30, SAP C++ 全局)、bd04(23)、ak341(20)、cbd600(18, SAP C++ 类)、k39/k71/a685/bd400/k720/kb51/k74/a13/a16/a544/bd90/cbd930 零散; SAP C++ 侧仅 9 个(33 个规格内 TU 编译失败: Data_Page/Catalog_Instance/SysView_* + OMS 边界), legacy 222 残错的符号未被拉入规格链。**结论**: VDN 追逐机制工作正常(能供符号全部解析), 距离内核链接闭合的剩余工作 = VDN 未清零模块(以 vak10/vbd04/vak341 为最大户)+ SAP C++ 层 33 个失败 TU + 双头墙模块(gg06/gg999)定性。**工具侧**: link_kernel 懒编译 defines 补 -DUNIX(与批量线一致); VDN_OBJ_DIR 符号链接到批量线 vdnobj(290 .o)。
  - **迭代 68**: **前沿清理 7 个模块 + 排除 3 个编译器代差墙 + 一次注册键回归的修复**——① **Pascal 优先级交集子集**: `att * attrs = att`(交集=自身 ⟺ 子集)→ ± 分支扩展 `*` 交集的 C==A/C==B 形态 → subsetOf(vin59; 其余交集比较形态无 API, 保持原文)。② **解引用 lhs 的串赋值**: `p^ := '...'` 的 lhs='* p' 缺括号 → assign_text 三处分支(多段字面量/m_str/macro)统一 `(* p).rawAssign`(vkb38/vta14)。③ **sysint 别名**: 汇编桩模块 ven12a 的 `sysint` 全库无 typedef → _c_param_type 别名 tsp00_Int4(ven12a)。④ **区间字面量交集判空**: `[vt_red..vt_light_blue] * colors <> []` — includes 无法枚举区间 → 临时集 ×2 + delSet/equal(迭代 61 同构; `_set_lit_stmt` 的区间走既有 `_set_range_add` 循环)(vin06); 字面量子集 `[a,b] <= S` → includes AND 链(vin11)。⑤ **vxt02 排除**: vxt02.h trace_record union 成员含非平凡拷贝赋值(OldPascalString 系), C++03/g++11 不可编译; SAP 侧仅 Pascal 编译(无 vxt02.cpp), 编译器代差墙 → batchgen.EXCLUDE(与 vos04u/vos38a 同), 分母 416 → 413。⑥ **匿名记录数组的注册键**: `m : ARRAY OF RECORD` 的字段注册键带 `__DIMS__` 后缀, 与链处理经 _elem_class 剥离后的 elem 键不匹配 → 注册时补剥离键(run10 丢 vut03 → run11 恢复; vut03 `memcpy(m [i] t, ...)` 点被吞)。⑦ **度量**: 0 错误 285 → **290**/413(+5: vin59 vkb38 vta14 ven12a vin06 vin11 vut12 中 5 净增 + vut03, 零丢失; 分母 416→413 排除 3), syms(union) 9491, ≤15 错 34 → 33。错误前沿: vta14 1, vin50 5, vin05/vin25/vin57/vxt03 6, vin13 7, vkb39/vkb51 8。**过程记录**: 迭代 67 的 rawAssign 分支回归(丢 19)经三层守卫收口后, 迭代 68 无复发; 区间字面量的"集合与枚举值比较"首版语义错误(set >= elem)被 g++ 即时暴露, 换 delSet/equal 同构后通过。
  - **迭代 68**: **前沿清理 7 个模块 + 排除 3 个编译器代差墙 + 一次注册键回归的修复**——① **Pascal 优先级交集子集**: `att * attrs = att`(交集=自身 ⟺ 子集)→ ± 分支扩展 `*` 交集的 C==A/C==B 形态 → subsetOf(vin59; 其余交集比较形态无 API, 保持原文)。② **解引用 lhs 的串赋值**: `p^ := '...'` 的 lhs='* p' 缺括号 → assign_text 三处分支(多段字面量/m_str/macro)统一 `(* p).rawAssign`(vkb38/vta14)。③ **sysint 别名**: 汇编桩模块 ven12a 的 `sysint` 全库无 typedef → _c_param_type 别名 tsp00_Int4(ven12a)。④ **区间字面量交集判空**: `[vt_red..vt_light_blue] * colors <> []` — includes 无法枚举区间 → 临时集 ×2 + delSet/equal(迭代 61 同构; `_set_lit_stmt` 的区间走既有 `_set_range_add` 循环)(vin06); 字面量子集 `[a,b] <= S` → includes AND 链(vin11)。⑤ **vxt02 排除**: vxt02.h trace_record union 成员含非平凡拷贝赋值(OldPascalString 系), C++03/g++11 不可编译; SAP 侧仅 Pascal 编译(无 vxt02.cpp), 编译器代差墙 → batchgen.EXCLUDE(与 vos04u/vos38a 同), 分母 416 → 413。⑥ **匿名记录数组的注册键**: `m : ARRAY OF RECORD` 的字段注册键带 `__DIMS__` 后缀, 与链处理经 _elem_class 剥离后的 elem 键不匹配 → 注册时补剥离键(run10 丢 vut03 → run11 恢复; vut03 `memcpy(m [i] t, ...)` 点被吞)。⑦ **度量**: 0 错误 285 → **290**/413(+5: vin59 vkb38 vta14 ven12a vin06 vin11 vut12 中 5 净增 + vut03, 零丢失; 分母 416→413 排除 3), syms(union) 9491, ≤15 错 34 → 33。错误前沿: vta14 1, vin50 5, vin05/vin25/vin57/vxt03 6, vin13 7, vkb39/vkb51 8。**过程记录**: 迭代 67 的 rawAssign 分支回归(丢 19)经三层守卫收口后, 迭代 68 无复发; 区间字面量的"集合与枚举值比较"首版语义错误(set >= elem)被 g++ 即时暴露, 换 delSet/equal 同构后通过。
  - **迭代 67**: **前沿清理 7 个模块 + 五个共享根因修复 + 一次回归的定位与回守**——① **集合字段与集合关系补全(迭代 66 延伸)**: `_load_sap_members` 补 `SET_VAR_MSP00(var, elem, max, bytes)` 字段分支(vta01 states_td.debugging 字段类型文本此前为空, 集合比较分支失效); states_td 类名在 vta01/vta02 两头不同 elem → 平级字面量集合比较的临时量改 `__typeof__(lhs)`, 免疫按类名合并的全局字段表覆盖; 集合关系 `A >= B`(tsp00_Set 无 `>=`)→ `B.subsetOf(A)`(严格 `>`/`<` 补 not-equal), 赋值(assign_text)与表达式(_str_compare)双入口, 嵌套下标 rhs 以 `.`/`[` 续段向前融合(vak681)。② **下标剥离逐层化**: `_chain_tail_type` 的 `\[[^\]]*\]` 深度盲——嵌套下标 `mt_arr [jir_best_jstrat [_actual_table] . bjr_mtab_ind]` 被单层正则吃坏(孤儿 `]` 使尾字段 None)→ 逐层剥最内层 + `\x00` 占位折叠(vak681, 共享根因)。③ **VAR char 引用形参**: `char&` 不能绑 teo00_Byte 左值 → _wrap_arg/_ptr_casts 双路径补 `((char &)(arg))` 引用 cast(vin04/vin21 s30gad(uc_msg[1]))。④ **集合字面量实参**: has_str 路径(含字符串实参的调用)缺 `_setp` 分支被一票否决跳过; 补齐 + `_wrap_arg` 同构分支(vut07 t14bufdisplay(..., [utds_minbuf, utds_display], ...))。⑤ **匿名记录 VAR 字段注册**: proc 局部 `utyp_map_c2 : RECORD CASE ... END` 字段未注册为伪类 → 字段名 `ut` 撞枚举值时点链走裸名分支('.'被吞, `memcpy(utyp_map_c2 ut, ...)`); 注册双键=变量名+类型文本(vut12)。⑥ **值 typedef 别名**: `_elem_class` 的 `clean in tt` 守卫切断 `tsp_decimal_presentation → tsp00_DecimalPresentation` 直接别名 → 直追目标(vsp44 thousand_token 的 char 判定)。⑦ **串类型宏 typedef**: `OLDPASCALSTRING/CSTRING/PASCALSTRING_TYPE_MSP00 (name, size)` 不入 typedef_target(带 '(' 的宏 typedef, 迭代 4 正则不识别)→ 补映射到 C++ 形态, _STR_TYPES 链遍历贯通(vin09 tin_date_mask_string)。⑧ **串类 := 裸名**: `x := default_date_mask`(cpp 内层 #define, _macro_str 不可见)→ lt 回退链解析 + lt_str 兼容形态文本(`tsp00_OldPascalString<...>`) + 裸名 rhs 一律 rawAssign(vin09)。⑨ **P7 扩展**: vta02.h 同款 `typedef struct tsp00_MoveObj` 非法形式(vta02)。⑩ **回归与回守(run8 丢 19 → run9 零丢失)**: ⑧ 的 rawAssign 分支对**指针形态**误发射——`_STR_TYPES` 集合经 typedef 链遍历天然含指针形态(`tsp00_MoveObjPtr → tsp00_MoveObj → OldPascalString<8192>`, SAP C++ 的真实继承), 集合成员检查无法区分指针与值。三层守卫: 类型后缀(Ptr/ptr/*)+ 解引用 lhs(`* p`)+ **RHS 指针排除**(`_is_ptr(chain_tail(rhs))` — 指针赋值的 rhs 本身是指针型)。试错记录: 直接"去污染"(链遍历跳过指针形态)反而丢 2 个——指针形态的集合成员检查在既有分支承重; 最后以调用点守卫收口。⑪ **度量**: 0 错误 278 → **285**/416(+7: vta02 vin04 vin09 vin21 vsp44 vut07 vut12, 零丢失), syms(union) 9154, ≤15 错 36 → 34。错误前沿: vin59/vkb38/vta14 各 1 错, ven12a/vin06/vin11/vxt02 各 5 错。**另记录**: vin07.cpp 有整段原始 Pascal 泄漏(大规模解析失步, 错误数被显示截断掩盖, 待专项)。
  - **迭代 67**: **前沿清理 7 个模块 + 五个共享根因修复 + 一次回归的定位与回守**——① **集合字段与集合关系补全(迭代 66 延伸)**: `_load_sap_members` 补 `SET_VAR_MSP00(var, elem, max, bytes)` 字段分支(vta01 states_td.debugging 字段类型文本此前为空, 集合比较分支失效); states_td 类名在 vta01/vta02 两头不同 elem → 平级字面量集合比较的临时量改 `__typeof__(lhs)`, 免疫按类名合并的全局字段表覆盖; 集合关系 `A >= B`(tsp00_Set 无 `>=`)→ `B.subsetOf(A)`(严格 `>`/`<` 补 not-equal), 赋值(assign_text)与表达式(_str_compare)双入口, 嵌套下标 rhs 以 `.`/`[` 续段向前融合(vak681)。② **下标剥离逐层化**: `_chain_tail_type` 的 `\[[^\]]*\]` 深度盲——嵌套下标 `mt_arr [jir_best_jstrat [_actual_table] . bjr_mtab_ind]` 被单层正则吃坏(孤儿 `]` 使尾字段 None)→ 逐层剥最内层 + `\x00` 占位折叠(vak681, 共享根因)。③ **VAR char 引用形参**: `char&` 不能绑 teo00_Byte 左值 → _wrap_arg/_ptr_casts 双路径补 `((char &)(arg))` 引用 cast(vin04/vin21 s30gad(uc_msg[1]))。④ **集合字面量实参**: has_str 路径(含字符串实参的调用)缺 `_setp` 分支被一票否决跳过; 补齐 + `_wrap_arg` 同构分支(vut07 t14bufdisplay(..., [utds_minbuf, utds_display], ...))。⑤ **匿名记录 VAR 字段注册**: proc 局部 `utyp_map_c2 : RECORD CASE ... END` 字段未注册为伪类 → 字段名 `ut` 撞枚举值时点链走裸名分支('.'被吞, `memcpy(utyp_map_c2 ut, ...)`); 注册双键=变量名+类型文本(vut12)。⑥ **值 typedef 别名**: `_elem_class` 的 `clean in tt` 守卫切断 `tsp_decimal_presentation → tsp00_DecimalPresentation` 直接别名 → 直追目标(vsp44 thousand_token 的 char 判定)。⑦ **串类型宏 typedef**: `OLDPASCALSTRING/CSTRING/PASCALSTRING_TYPE_MSP00 (name, size)` 不入 typedef_target(带 '(' 的宏 typedef, 迭代 4 正则不识别)→ 补映射到 C++ 形态, _STR_TYPES 链遍历贯通(vin09 tin_date_mask_string)。⑧ **串类 := 裸名**: `x := default_date_mask`(cpp 内层 #define, _macro_str 不可见)→ lt 回退链解析 + lt_str 兼容形态文本(`tsp00_OldPascalString<...>`) + 裸名 rhs 一律 rawAssign(vin09)。⑨ **P7 扩展**: vta02.h 同款 `typedef struct tsp00_MoveObj` 非法形式(vta02)。⑩ **回归与回守(run8 丢 19 → run9 零丢失)**: ⑧ 的 rawAssign 分支对**指针形态**误发射——`_STR_TYPES` 经 typedef 链遍历天然含指针形态(`tsp00_MoveObjPtr → tsp00_MoveObj → OldPascalString<8192>`, SAP C++ 真实继承), 集合成员检查无法区分指针与值。三层守卫: 类型后缀(Ptr/ptr/*)+ 解引用 lhs(`* p`)+ **RHS 指针排除**(`_is_ptr(chain_tail(rhs))` — 指针赋值的 rhs 本身是指针型)。试错记录: 直接"去污染"(链遍历跳过指针形态)反而丢 2 个——指针形态的集合成员检查在既有分支承重; 最后以调用点守卫收口。⑪ **度量**: 0 错误 278 → **285**/416(+7: vta02 vin04 vin09 vin21 vsp44 vut07 vut12, 零丢失), syms(union) 9154, ≤15 错 36 → 34。错误前沿: vin59/vkb38/vta14 各 1 错, ven12a/vin06/vin11/vxt02 各 5 错。**另记录**: vin07.cpp 有整段原始 Pascal 泄漏(大规模解析失步, 错误数被显示截断掩盖, 待专项)。
  - **迭代 66**: **前沿清理 7 个模块 + 三个共享根因修复**——① **集合字段/集合关系**: `_load_sap_members` 补 `SET_VAR_MSP00(var, elem, max, bytes)` 字段分支(类型文本此前为空, vta01 `states_td.debugging` 的集合比较分支失效); `SET OF` 字段的 elem 枚举有类名碰撞(states_td 在 vta01/vta02 两头不同 elem)→ 平级字面量集合比较的临时量改 `__typeof__(lhs)`, 免疫按类名合并的全局字段表覆盖; 集合关系 `A >= B`(tsp00_Set 无 `>=` 运算符)→ `B.subsetOf(A)`, 严格 `>`/`<` 补 not-equal, `<=` 同构(vak681; 赋值路径 assign_text 与表达式路径 _str_compare 双入口)。② **下标剥离逐层化**: `_chain_tail_type` 的 `\[[^\]]*\]` 深度盲, 嵌套下标 `mt_arr [jir_best_jstrat [_actual_table] . bjr_mtab_ind]` 被单层正则吃坏(孤儿 `]` 使尾字段查 None)→ 逐层剥最内层括号 + `\x00` 占位折叠(vak681; 共享根因)。③ **标量赋值**: `tsp00_Shortreal/Longreal/Int4` 等标量被 type_size_of 误走字节拷贝 → `memcpy(accessor(), ...)` 的标量引用实参不能转 void*(vin35 map_real/map_c8); 修: 标量类型直赋 `=` + memcpy 分支对裸 accessor 实参 `(char *)&(...)`(数组 accessor 取址后地址不变, 兼容)。④ **子界局部变量**: `_fold_ranges`(迭代 7)把 `f1 .. f_down` 折叠成 `f1...f_down` 单 token, 绕过了迭代 4 的子界→Int4 分支 → read_type 补折叠形态(vin86; 迭代 4/7 的长时延交互)。⑤ **vbd06 原型对齐**: SAP ptocProto 的 `const char*/void*` 与 VDN 线 `tsp00_C4&/tbd_univ_ptr` 冲突(hbd06.h 与本模块定义双声明)→ P9 补丁对齐 hbd06.h 原型 + 补 gbd00.h include(tbd_univ_ptr 定义; 全库唯一 include 此头的即 vbd06, 级联面为零; 迭代 61 的遗留项按"P9 对齐而非定义跟随原型"落定——函数体用 nodeaddr()/plistaddr() 方法, 跟随 void* 需深改函数体)。⑥ **C 风格注释**: mfspl 产物混有 `/* conversion function return codes */`, FUNCTION 声明扫描误捕出 `return` 过程名(vpr00c `static void return(void);`)→ mfspl 输出统一剥 `/* */`(注释不承载语义)。⑦ **度量**: 0 错误 271 → **278**/416(+7: vak681 vbd06 vin35 vin86 vpa00odc(级联) vpr00c vta01, 零丢失), syms(union) 8821, ≤15 错 38 → 36。错误前沿: vta02 2, vin09/vsp44/vut12 3, vin04/vin21/vut07 4。
  - **迭代 65**: **环境重建 + 工具入库 + 前沿清理 21 个模块**——① **环境重建**: /tmp 全损(genhdr/cc_shadow/批量脚本/符号索引)后按 REVIVAL 记录复原: 批量清单 = src 下全部 `v*` 无点文件(416, 含 80 个 `*c` 头源); genhdr 经 genall.py 重建(475 生成 + 6 失败——均为实现模块, 头由 cc_shadow 侧 SAP 原头供给); 工件补丁 P1–P6 重打(幂等)。**批量驱动入库 `tools/batchgen.py`**(原 /tmp/batch_gen.py 临时脚本): 8 进程 gen_c+编译+错误归档+符号索引; include 剖面必须用 descinc.incdirs(**每个 cc_shadow 子目录一个 -I**——g++ 的 -I 不递归, 手写路径会让 SAP 已修复的 cc_shadow/ak/vak001.h 输给 genhdr 的坏副本)。② **并行竞态**: mfspl 直接写 work/<mod>.def, 8 worker 并发时另一进程读到半截文件 → 导出全局 extern 丢失(vak42/44/47/49/43 随机丢 `a40yes_no`)。修: 临时名 + os.replace 原子替换。③ **concom 长线 bug——大小写**: 源里有 `& IFDEF TRACE` 全大写形态, concom_text 把 ctrl 传给 cc_eval 前只 lower 了关键字侧, cc_eval 的正则大小写敏感 → `DEF TRACE` 不匹配 → **块永远被静默剥离**; `&ifdef` 小写因 `'ifdef'[2:]='def'` 碰巧工作。修: cc_eval 全部正则 re.I + 变量名小写归一。连带激活了此前被错误剥离的大写 `&IFNDEF` 块(vni00c/vox30x/vpa00vrc 等 10 个级联清零)。④ **trace 剖面按证据定**: vpr01 的 trace 块引用**全库无声明**的 `kapacount`, vsp47 有 Pascal writeln → SAP 生产构建 trace 是关的; 唯一例外 vak725(声明在 `&ifdef trace` 内、调用在守卫外)。解法: CC_VARS 默认 trace 关 + `genvdnc.TRACE_ON = {'vak725'}` 按模块白名单。⑤ **集合差比较**: `(A - B) <> C`(双集合变量, 右侧可字面量/变量)→ statement-expression 临时量 `_s0 = A; _s0.delSet(B); !_s0.equal(C)`(vak684/vak690); parts 表示里括号是独立 token, 从 `)` 向回配对取组内三元组; 平级集合变量比较 `A == C` → `A.equal(C)`。⑥ **语句内置**: `new(p)` → `p = new <deref 点类型>;`(vin021/vin02; malloc 回退); `dispose` → delete; 体末空语句标号 `999: END` → `lab999: ;`——**首版实现在 pos+=2 之后才判 END, 会造成 vxt08 下游解析失步(`mess_type.t` 丢点), 改为消费前看 tk(2)**。⑦ **工件补丁 P7/P8**: P7 vak260.h `typedef struct tsp00_MoveObjPtr`(B4 再生成引入, gsp00.h 已有指针 typedef, C++ 非法); P8 vin56/vut03 guard 缺 `#endif` 补齐(vin52/vin57 的残缺 guard **故意不修**——泄漏行为承重, 修后 +8/+5 错)+ gos00.h 裸 windows.h/process.h 加 `_WIN32` 守卫(src+cc_shadow+genhdr 三处)。⑧ **`-DUNIX`**: SAP 头惯用 `#if defined(UNIX)` 分支(vpr00.h 的 cpr_parsidnull 第 4 变体), VDN 批量线从未定义 → 批量线 defines 加 -DUNIX(仅批量线, 不动共享 DEFS_BASE)。⑨ **机制回退教训**: "宏常量出处注入"(_DEFINE_SRC → 按 cpp 词匹配补 include)**因宏名与普通标识符撞名**一次性拖入 22 个无关头(gos00k.h→winsock 连锁), 回退; vpr00 类需求由既有 desc 全局 inc 行(GLOBAL_INC['pr'] 含 vpr00)覆盖。⑩ **定性未修**: vos04u/vos38a = os 适配层, gos00k.h 及 CHAR 段为 Windows/IA64 专属(vos38a 在 desc 里 `&if $MACHINE in [IA64]`), 按章程"砍 ia64/Windows", 待链接阶段决定排除或 stub; vin56 的 `new(t.p)` 在零错误版中静默消失(上游解析失步吞语句, 迭代 63 主题的又一例)。⑪ **度量**: 0 错误 250 → **271**/416(+21, 零丢失), syms(union 口径)8543(与旧 5270 口径不同不可比), ≤15 错 42 → 38。新清零 21: vak684 vak690 vak725 ven38a vin02 vin021 vin08 vin56 vni00c vox30x vpa00vrc vpa00wic vpi00vc vpi30cac vpr01b vpr03 vps31c vsp002c vsp003c vsp009c vut03。**过程教训×2**: 编辑与全量批跑并发 → run 混入半成品代码(71 个 GEN 崩溃)数据作废, 批跑期间严禁改工具; 全量检查点(run3)在大回归扩散前拦住了 trace 全局开关的 78 个模块回归。新前沿: vak681/vpr00c 各 1 错, vbd06/vin35/vin86/vta01 各 2 错。
  - **迭代 64**: **前沿清理 12 个模块 + `tgg90_Cint` 串字段 + 两个工件补丁**——① **`ciN_gg00`**(`tgg90_Cint<N>`/`tgg91_*` 的 Pascal 侧串字段, SAP C++ 无此成员): 此前规则是"就是父对象本身"直接跳掉, 但这版头里类的非只读 `operator[]` 被注释掉了, `x.ci2_gg00[1] := 0` 成了只读访问(vak73/vak37/vkb64/vak93)。改为按 `((tsp00_CN &)(x))` 引用访问, 后接方法调用要再包一层括号(否则 `.rawEqual` 绑到内层括号上)。② **`tgg90_Cint` 类间比较**: 类只有 `>` `>=`(`==` 仅 Cint2 有) → `a < b` 发射为 `b > a`, 相等用 `memcmp`(vkb50/vkb51)。③ **工件补丁 P5 `gkb05.h`**: C++ 下 `tkb05_KernelOid` 是 `tgg92_KernelOid`, 但 VDN Pascal 时代它就是 `tgg00_OidSpace`(两者互换着用, SAP 头的 `kb51IsObjTransUsed` 也取 `tgg00_OidSpace&`) → VDN 线按 Pascal 时代定义; 一次清掉 vkb50/vkb52 共 24 个未定义符号的属主(vkb51 另有大小写与 SAP 改签名问题)。**P6 `gak68.h`**: ptoc 把实数字面量拆开 `(1.0 E + 38)`。④ **指针赋值**: `@x` 赋给指针变量/字段/数组元素 → 显式 cast(vak91/vkb78); `@f(args)` 取函数地址(全库唯一, `vinit_akdump_ptr` 的函数指针形参); 无类型指针 `p[i] := @x` 元素类型由赋值推断为指针。`_chain_tail_type` 补"被下标的 `^ARRAY` 指针→元素类型"和数组变量的 `__DIMS__` 后缀; 内联记录(`ARRAY OF RECORD`)的字段按类型文本注册。⑤ **集合**: 右侧集合链允许外层括号 `A = (B - [x] + [y])`(vak505); 交集赋值 `x := A * [e1, e2]` → 逐元素 `includes/addElement`(Set/SmallSet 通用, vak262); 跨 Set 实例化赋值(`tak_columnset` ← `tgg00_ColumnSet`, 同元素同上界字节数不同)按元素范围逐个复制(按 C 类型名比较——`_resolve_t` 会把两者归一成同一文本); `*` 后的集合字面量也要融合; `SET OF lo..hi` 的子界已被折叠成 `lo...hi` 单 token(vak51)。⑥ **潜伏 bug 暴露**: `_chain_tail_type` 返回类型时 `.replace('const', '')` 把 `tak_constraintrecord` 删成 `tak_raintrecord`——此前没人拿它的返回值当 C 类型用; 四处统一为整词剥除 `_strip_qual`。⑦ 其它: genhdr 已有的枚举在声明里当类型用时注入定义头(`_TYPE_INC_NEED`, 按模块重置, 自身的头不注入——SAP 原头 `vin56.h` 的 guard 缺 `#endif`; 已被 include 链声明的也不注入——`tin_comp_label` 在 vin00.h/vin25.h 两处定义); char 字段/`(char)(x)` 不做串比较(`_macro_str` 扩展到 `#define X "str"` 后暴露); Pascal 类型名不区分大小写(`Integer`)。**指针类型变量互赋的 cast 规则试过又回退**: 链类型对"指针指向数组"不可靠, vkb51 误伤 5 处。⑧ **度量**: 0 错误 235 → **250**/416, syms 4684 → 5270, ≤15 错 55 → 42, 前沿 31 → **26**(新进 vut12/vta14/vkb39/vos04u/vut03/vut07 等: 新入池对象引用了它们), 链接未定义 552 → 585(池 244 → 259 个对象, 原始数随池增长, 以前沿为准)。新清零 15: vak262 vak37 vak49 vak505 vak51 vak680 vak73 vak91 vkb50 vkb52 vkb64 vkb78 vsp41 vut13 vxt08。三次全量: 第一次丢 3 个(vak362 的 const 子串、vin51/vin58 的自身头注入), 第二次丢 1 个(vak641 的 `(char)(x)`), 全部修复后第三次零丢失。
  - **迭代 63**: **前沿模块清理 + 四处"零错误但语义错误"的修正**——① **正确性修复(不只是编译, 影响此前所有"零错误"模块)**: (a) `p^[i]`(p 指向串/数组类,非 `^ARRAY` typedef)此前生成 `p[i]`——对 `tsp00_Buf*` 是指针算术,偏移 8K 而非 1 字节,`-fpermissive` 下只是警告(vbd37 `source_ptr^[3]`); 现在显式 `^` 一律 `(*p)[i]`,一次 `^` 只对应一次下标(`mb_st^[i].ecol_tab[2]` 不能二次包装)。(b) Pascal 单字符串与字符比较 `tablen[1] = "D"` 生成 `"D"`(`const char*`),是指针比较、恒假(vak06 多处); 赋给 char 变量 `memcpy(c, " ", 1)` 把字符值当地址写(vak01); 比较侧 `_str_compare` 对单字母 lhs 有"当作 char 局部直接返回"的捷径,集合 `p <> []` 也撞上(vak22)。三处(比较/赋值/传参)统一用 `_one_char` 转 char 字面量,捷径跳过集合字面量。(c) `_str_compare` 每轮只做一处替换,但集合交集判空替换后没进入下一轮,同一轮第二个循环把 `B <> []` 先吃掉(vak660 `[r_ins,r_upd,r_del] * priv_all_set <> []`)。② **Pascal 运算优先级**(`=`/`<>` 比 `+`/`-`/`*` 低): `found := required_priv - priv.priv_all_set = []` 是 `(A - B) = []` ⟺ `A.subsetOf(B)`(vak06); `bool := A <> B + [x] - [y]` 右侧是集合链→临时量(vak74; `_set_split` 遇首段以比较结尾不再当集合赋值)。③ **链类型解析** `_chain_tail_type`: 先整体剥下标再按 `.` 切(下标表达式里也有 `.`),数组字段/`ARRAYxxx_MSP00` 宏取元素类型——`cr_columns[i].ch_type() = [x]`(vak61)、`priv_col[i] := priv_col[i] + priv_col[j]` 集合 `+`→`addSet`(vak06; `assign_text` 的 lhs 集合判定改用链类型)。④ **SAP 头声明的无参 `externPascal` 函数**当值用须加 `()`(`g01maxuser * sizeof(x)`,vak42); `.use` 把它登记成变量时 SAP 头优先; 但本模块同名变量、当前函数返回值赋值(`fn := x`)不在其列—— vak260/vgg01/vbd01 的回归都源于此。⑤ 零散: `@(p^)` 折叠为 `p`; 异类指针比较向右侧类型 cast(`tsp00_Void` 是类),解引用表达式除外(vak28 回归); 引用形参收到不同指针类型的左值→引用 cast(vak507 `void*` 字段传 `char*&`; Pascal 指针互通),裸名实参类型已知且与形参不同也 cast; 值传枚举形参(C++ 里是 `X_Param`,`tsp00_Enum` 无转换构造)转传 VAR 枚举形参→`becomes` 临时量(vak93/vak74); 单字符字面量宏赋给串类 `x[0] = '\x00'`(vak660 `csp_defined_byte`,链尾已带下标的串不加); 指数形式的实数字面量 token(vbd72 `2.2e-16`); 与头文件枚举值同名的变量改名(vak260 `p_index`; FOR 循环变量同步); 前向引用的记录类型 `Ptr = ^T; T = RECORD`→先声明 `struct T`(vak260); 枚举"已在 genhdr"的判定从 any 改 all(`(hour, min, sec)` 只有 hour 是别处枚举值,vkb79); 变体记录的带名 CASE 选择子(ptoc 丢弃; 全库唯一一例 vak27 `sc_reason`,源码有 `CASE scan_record.sc_reason OF`; 工件补丁 P4 + 翻译器自身记录定义也保留选择子)。⑥ **度量**: 0 错误 216 → **235**/416, syms 4019 → 4684, ≤15 错 66 → 55, 前沿 46 → **31**(新进 vak681/vkb78), 链接未定义 631 → **552**。新清零 19: vak06 vak14 vak21 vak22 vak260 vak27 vak42 vak507 vak61 vak660 vak74 vak93 vbd37 vbd72 vin14 vin53 vkb79 vsp40 vta09。**第一轮全量丢了 8 个**(vak28/vak362/vbd01/vgg01/vgg02/vkb57/vut05/vut11: 指针比较规则误伤 `(*p)`、FOR 循环变量改名不一致、本模块函数返回值被当无参函数),全部修复后第二轮零丢失。`batch_errors/` 里非本批模块的错误文件是陈旧的(vbd33 早已清零),不能当现状用; 前沿计算落成 `frontier.py`(未定义符号→归一化名字→生成码里的定义者→非零错误模块)。
  - **迭代 62**: **跨模块导出全局 + 缓冲区/引用实参处理 + 一次大回归的定位**——① **导出全局索引**(vak44 引用 vak40 的 `a40yes_no` 却没有 extern): 迭代 53 的导入机制只扫 `.use`,而模块导出全局声明在 `.def` 的 VAR 段。新增 `_def_globals()`。**首版有 bug**: 用 `re.search` 找任意 `VAR`,把过程参数表里的 `(VAR p1 : tpc_globals)` 和过程局部的 `VAR year : integer` 也当成导出全局,给无关模块发出伪 extern。模块级 VAR 段只可能在第一个 PROCEDURE 之前,按此重写后索引从 722 条(含大量误报)缩到 183 条。② 哪些导入需要 extern 由翻译器记录(`foreign_refs`),不再在 cpp 文本里搜名字(会撞上同名参数/局部变量)。③ 导入的全局名不再遮蔽同名的 WITH 字段(vak09 的 `tree`);参数/局部的归属按函数区分(别的过程声明过同名参数不算本模块的)。④ 无类型缓冲区参数(`void*`/`const void*`/`char*`/`tsp00_MoveObj`/`tsp00_Buf`)收到非指针左值时取址;引用参数收到类型不同的左值加引用 cast(Pascal 不严格的按位复用)。⑤ 小修: `ARRAY[boolean]` 为 2 个元素;记录字段名是 C++ 关键字时声明处与使用处同时改名;集合与非空字面量比较;串字段 := gg90/gg91 对象按字节拷贝;`p^ := rec` 不再给指针加 cast。⑥ **大回归与定位**: 首次全量 206→176(丢 37 个)。加两个临时开关在同一批模块上二分:**35 个出自"调用点以 SAP 头原型为准 + 自动补 include"**(关掉后全部恢复),2 个出自上面 `.def` 索引的 bug(已修)。修复后 **全量 0 错误 206→216(416 模块,零丢失,+10)、syms 4019;链接池 225 对象,undefined 627→631(持平);依赖前沿 55→46 个未清零属主模块**。**默认关闭的实验机制**(`genvdnc.SAPPROTO`/`SAPINJECT`,环境变量 `VDN_SAPPROTO=1`/`VDN_SAPINJECT=1` 开启): `.use` 的 Pascal 签名与 SAP 实际 C 原型会不一致(`s30eq`: `.use` 写 `VAR a,b : tsp00_C3`,头是 `const void*`),vak73 的根因即此,方向是对的;但开启后调用点要处理的不匹配形态很多(引用到指针的参数收到别的指针类型、`char*` 参数收到 `tsp00_Void` 对象…),按文件判定"类型都在 VDN 体系内"也不足以保证补进来的头能编过(vgg03/vgg04/vkb57/vkb92 各几十到上百个错)。**后续用那 37 个模块作测试集逐类完成**,vak73 暂留 1 错。**过程教训**: 这轮改动触及名字解析和调用点包装这类横切逻辑,我只在 9 个模块上验证、靠"打补丁→重测"逐个消错误就继续,全量才暴露 37 个回归。横切改动应先在更大集合上验证
  - **迭代 61**: **集合逻辑修正 + 名字表参数 + 实数字面量**——① **正确性修复(不只是编译)**: 空集判定 `set == []` 此前拿默认构造的 `tsp00_Set/SmallSet` 当空集,而这两个类没有用户声明的构造函数,`data_IV` 是未初始化内存——比较能编译但读的是垃圾。改为 `clear()` 过的临时量。**影响迭代 51 以来所有用过空集判定的模块**(它们"零错误"但结果是未定义的)。② 集合类型判定从"类型名含 set 子串"改为沿 typedef 链确认(`_is_set_type`)——`MAX_COLUMNOFFSETS` 里的 "sets" 曾把纯算术赋值变成集合运算(vak56/vak55)。③ 新增形态: `x in s + 集合变量`(非字面量操作数)、`A * B (=|<>) []`(交集判空;SmallSet 无 intersectOf,用 A 去掉 B 仍等于 A 即 delSet+equal)、赋值右侧外层括号与开头括号组展开(只展开开头: `A - (B - C)` 展开会变语义)、`OTHERWISE` 进表达式停止字(无分号的 ELSE 分支会吞掉它)。④ `pascal_params_to_c` 与 `.use` 签名表对"一个类型带多个名字"(`VAR fn, next_fn : T`)整段丢弃 → 声明少参数(vbd01 `b17succ_fdir`,该模块对应 34 个链接未定义)。⑤ VAR 缓冲区参数收到裸名集合/记录变量时取址。⑥ 实数字面量 `0.1` 此前被拆成三个 token(vbd50/vgg17)。⑦ `ELSE` 空分支:**只在 else 处放行,不在 `statement()` 入口加通用守卫**——那里的垃圾输出同时是解析失步的报警,通用吞掉会把失步变成能编译的缺语句代码。⑧ `type_size_of` 不再从内联 union 类型文本里捡尺寸(vak11)。**全量 0 错误 183→206(416 模块,零丢失,+23)、syms 3570;链接池 215 对象,undefined 740→627;依赖前沿 72→55 个未清零属主模块**(前列: vak10 46、vak06 36、vkb51 29、vak262/vkb50 22)。清掉的前沿模块: vak54/vak663/vak56/vak55/vgg03/vak11/vbd01/vbd50/vgg17/vak60。**未处理**: vbd06 本模块过程定义与 SAP 头原型签名不一致(SAP 用 `const char*`/`void*`,我方译成引用/结构体值;需让定义跟随 SAP 原型并适配函数体)。池同步脚本加了"不完整即中止"守卫(迭代 60 出现过 0/183 的异常)
  - **迭代 60**: **批量清单补全 + 前沿模块清理**——① **度量更正**: `batch_todo.json` 一直只有 394 个模块,而 `work/` 下有 416 个 VDN 模块——**22 个从未进入批量统计**,其中正好包含链接前沿的大户(vak10/vbd30/vkb57/vbd18/vbd61/k05/k33/k38/k43/k52/k63/k90/vsp78/vak261/vta02/03/05/12/320/vin30/33/vut02)。此前汇报的"153/394"分母不全。并入后其中 9 个本就是零错误(vak261/vbd18/vbd61/vin30/vin33/vkb33/vta03/vta05/vta12),一直没被入池。旧清单备份在 `batch_todo_394.json`。② 前沿模块清理(各自单独根因): **vbd30**(gg 类比较的 memcmp 分支只认字面量,宏名常量掉回 rawCompare → 先解析宏串值)、**vkb57**(`_deref_class` 对"指向数组的指针"`seq : ^tkb57_seq_cache` 多解一层到元素,丢了 `(*p)[i]` → 指针形式只解到数组名;函数结果赋值走 `assign_text` 补指针 cast)、**vkb63**(变体记录字段走 `read_type`,PACKED 未剥)、**vkb43**(VAR 缓冲区参数 C 类型 `void*`,下标 → `((char *)buf)[i]`)、**vsp78**(带转义的单字符 case 标签 → `_one_char`)。另: 模块级 ARRAY 类型注册 `_MOD_ARRAYS`;`_last_record_fields` 初始化(vak16/vak361 此前生成直接失败,现 51 错/0 错)。**全量 0 错误 162→183(416 模块,零丢失,+21 含连带 16 个)、syms 2851**。③ 链接: 池 192 对象,undefined 747→740——绝对值不适合衡量进度(入池同时带入自身依赖);**依赖前沿 86→72 个未清零属主模块**,前列: vak10 42、vbd01 34、vak06 32、vkb51 29、vkb50 22。近零前沿(清掉即闭合): vak54(3 错/16 符号)、vgg17(3/15)、vgg03(2/14)、vak11(3/11)、vak663(4/11)、vak60(1/9)、vak55(1/8)。**异常记录**: 首次池同步报 0/183 而对象文件确实存在,重跑后 183/183,原因未明;那次链接结果已作废
  - **迭代 59**: **跨模块过程链接性修复 + 链接依赖前沿定量**——① **根因**: 导出过程在属主模块是 `extern "C"` 定义,但调用方的 extern 声明是 C++ 链接 → mangle 不一致,链接永不匹配;此前只有 SAP 头(`externPascal`)恰好声明过的过程才能解析。修: 过程 extern 包进 `extern "C" { }`。② 配套: `_hdr_declares_g` 从"名字出现"收紧为"真原型(`name(`)"——仅被提及的名字(如 `s80uni_trans`)并无声明,按旧判定误跳过我方 extern 会 not declared(首版因此回归 vak05 18/vak07 12/vak35 9);SAP 头跳过逻辑同样应用到 `pending_externs`(`.use` 签名过时时以 SAP 头为准: `a01is_identifier` 的 `.use` 写 `VAR KnlIdentifier`,hak01.h 与定义是 `void*`)。③ **验证**: 全量 0 错误 153(150→153 零丢失,+vak508/vak661/vak67)、syms 2127;此前不匹配样本(`a011u_next_symbol` 等)全部解析。④ **链接指标换基线**: undefined 488→**759**——不是回归: 池内对象现在真正被拉进链接,暴露出对未清零模块的依赖尾巴;694 个 VDN 裸名在池内均无定义(属主未清零)。**依赖前沿 = 86 个属主模块**(615/694 可定位;前列: vak10 40、vbd01 31、vak06 30、vbd30 29、vkb57 22、vak262/vgg04/vkb50 各 17),清单在 `/tmp/opencode/link_frontier_modules.json`;另 79 个是模块级变量导出(`b01niltree_id` 族)与 C 侧(`a400SV*`/`ak341*`)。残留 C++ 链接项: liveCache 剪组 14、`SAPDB_*` 辅助 9、`cbd930_*`/`gg90*` 追踪、4 个 `ak*`(SAP 头以 C++ 链接声明)。**说明**: "旧 488 是因池对象未被拉入而少计"是推断,未用旧对象重链直接验证。此后链接进度以前沿模块数与清零数衡量,不再直接比较 undefined 绝对值
  - **迭代 58**: **嵌套过程 CONST 作用域 + 链接池 149 对象重测**——① 嵌套过程各自 CONST 段同名常量(各菜单过程自己的 `x_index`: 3/7)此前全部提升为模块 `#define` 后者覆盖前者 → 前面的过程拿到错值(case 重复、下标错位)。改为**发射期分类**: 同名唯一值 → 模块级 `#define`(内层过程可引用外层常量);同名多值 → 各过程内 `const` 局部。② 链接池 149 对象同步 + 索引(133 模块/14569 符号)→ **undefined 511→488**(首次实质下降,链接收敛开始显现)。**vut05 转正;全量 0 错误 150(149→150 零丢失,破 150)、syms 2070、≤15 错 104**。迭代 47→58 会话累计:0 错误 78→150(+72)、syms 646→2070
  - **迭代 57**: **chr 赋值字节形式 + 排除正则教训**——① `C1 := chr(N)` 族: `(char)(数值)` rhs 进 OldPascalString LHS → 临时 + 1 字节 memcpy(对齐 ptoc-C 字节语义);`(char)(标识符)` 形式排除——那是串变量的原始错误转换。**教训: 排除正则 `\w` 含数字,`(0)` 被误排除——首版门失效反复排查后定位**。② 连带 vak502/vgg01 转正。**vak35/vak502/vgg01 转正;全量 0 错误 149(146→149 零丢失)、syms 2018(1903→2018 破 2000)、≤15 错 108**。迭代 47→57 会话累计:0 错误 78→149(+71)、syms 646→2018
  - **迭代 56**: **下标指针元素身份保留**——chain 下标跳段: 元素类型本身是指针时(tak00_colinfo_ptr 族)保留指针身份进 `last_chain_ptrtype`(此前 `_elem_class` 多剥一层)——数组元素赋值按元素确切指针类型 cast(vak061: `bcolumn()[index] = (tak00_colinfo_ptr)(&bci_buf[...])`)。**vak061 转正;全量 0 错误 146(143→146 零丢失)、syms 1903、≤15 错 108**。迭代 47→56 会话累计:0 错误 78→146(+68)、syms 646→1903
  - **迭代 55**: **链尾指针类型传播**——① chain 跟踪 `last_chain_ptrtype`(指针跳段的 deref 前字段类型),`assign_text` 对链式指针成员赋值按字段确切类型 cast——union 成员(`univ_p.sys = &...`)与点链(`temp_cache_ptr->umi_termid = ...`)通吃;每跳重置防 stale 泄漏(vbd21/vpr01 首版回归即修);`sp1c_mess_type() = ...` 保持枚举 `.becomes` 路径。② `_type_body` 入口剥离 PACKED(PACKED ARRAY TYPE 段此前发 `typedef ARRAY x;` 垃圾,vak05)。③ 匿名 union 成员注册进 field_types(键=类型文本,只入 field_types 不入 class_map——成员是数据字段)。**vak05/vak41/vak59/vak34/vak362/vak501/vak542 转正,vak12 2→1;全量 0 错误 143(137→143 零丢失)、syms 1885(1648→1885)、≤15 错 113**。迭代 47→55 会话累计:0 错误 78→143(+65)、syms 646→1885
  - **迭代 54**: **单件扫尾与实验性分支回退**——① 尝试 union 成员类型解析 cast（vak41 univ_p.sys）与串类 ← char 字节拷贝（vak35 p_id）——**两分支过宽引发大回归**（vak12 2→61、vut05 3→49、vak36 1→30——`union {` 门命中所有变体记录成员、char 门命中串间赋值）——**全部回退**,vak12/vut05/vak35 复元。教训:赋值 cast 推广必须以链尾 ptr 标志+确切指针类型为前提,类型体文本解析不可靠。② ggg07.h VARKEY_GG07 建树补丁入 git（vak723 维持 0）。③ 全量确认 137/1648 稳定。**单件残留（各 1-2 错,留待专项）**: vak061（指针数组元素赋值）、vak35（C1 ← char）、vak41（union 成员 cast）、vak12/vut05/vak05/vak36/vkb45/vbd06（各 1-4 错混合）、vos04u/vos38a（Windows-only 排除决策）
  - **迭代 53 补充**: **模块 VAR 定义丢失修复 + 链接池全量同步**——① extern 导入表预注册进 module_var_types 后,模块自身 VAR 段被 `not in module_var_types` 去重跳过——**Own 全局定义丢失**(vak01.o 里 a01_i_* 数据符号全是 U,池内其他对象引用即 undefined)。VAR 段去重独立跟踪(emitted_gvars),定义必发。② 链接池从批量对象全量同步(137/137,含 B/D 数据符号)+ 符号索引刷新(121 模块/11036 符号)。③ 链接重测:undefined 614→**511**(池数据符号补齐生效)。④ **TRACE=YES 受控实验(批次 B)结论:净负**(124 vs 137,13 模块回归——fasttrace 代码激活的翻译成本大于收益;已回退,CC_VARS 维持无 TRACE)。批次 C 完成度量:undefined 构成 = 未清零模块级联(~248)+ liveCache 剪组(14)+ RTE(6)+ SAPDB 辅助(5)
  - **迭代 53**: **`.use` VAR 段参数泄漏源头修复 + VDN FROM 隐式导入**——① `_global_vars` 的 VAR 段扫描剥过程参数表(源头修复:此前 genvdnc 发射块剥了但索引本身没剥——过程参数名 n/pos/str/d_sparr/i01g 泄漏进全局变量索引,裸使用被当未声明全局 + 伪 extern 发射)。② **VDN `FROM` 隐式导入建模**:其他模块模块级 VAR 全局被本模块引用且非本模块所有 → 补 extern 声明(d_sparr ← vak001 → vak651/vak641、i01g → vin01),正确翻译 `dmli.d_sparr`(WITH 解析)。中途回归(vsp10/vsp42 等 11 模块 `tbd_node does not name a type`:泄漏的类型名宏参数被当全局)由类型名守卫+源头修复一并解决。**vak651/vak641/vin01/vak99/vin27/vin58/vin70/vkb722/vpr01/vta340 等 14 个转正;全量 0 错误 137(123→137 零丢失)、syms 1648(1354→1648)、≤15 错 116**。迭代 47→53 会话累计:0 错误 78→137(+59)、syms 646→1648
  - **迭代 52**: **WITH 未知层延迟兜底 + 模块 RECORD 注册 + `_field_type` 类域优先**——① 多层依赖 WITH(`WITH acv, ptr.ct_ptr^, a_cmd_stack DO`)中最近层的成员集为空即吞并成员——改为**暂记最近未知层、继续扫正匹配**,无正匹配才落兜底(vak542 89→11、vak664 135→29、vin11 96→8、vak13 120→80)。② 模块 TYPE 段 RECORD 注册进 class_map/field_types/fields_pure(此前模块本地记录对 WITH 解析/链尾类型不可见)。③ `_field_type` 类域查找优先、全局 `_ACC_RT` 仅兜底——跨类同名 accessor 污染链类型(`prefix` 撞名 → tin_edit_work_area.prefix 被误型为 C4 串,vin11 88 错)。**vpr11 转正;全量 0 错误 123(122→123 零丢失)、syms 1354(1203→1354)、≤15 错 115→124(中池错误下沉:WITH 修复揭开下游)**。迭代 47→52 会话累计:0 错误 78→123(+45)、syms 646→1354
  - **迭代 51**: **空集判定链尾类型解析 + typedef 豁免涟漪**——① `set == []` 空集判定的集合类型改由 `_chain_tail_type` 解析(变量/WITH 宿主/参数 + 逐字段 `_field_type` 走查 + `_ACC_RT` 兜底——替代过期的 expr 级 last_type);类型门放宽接受纯 typedef 名(tak_priv_desc 无 tsp00_/set 字样)。② 集合字面量融合移入每轮 wrap(多比较条件首次替换后需重融合)。③ **typedef 名豁免 WITH 宿主挂载的涟漪效应**:vak19/vak24/vak26/vak682/vak81/vsp03 等连带转正。④ 类扫描 ALLCAPS 宏守卫(ARRAY_TYPESTRING 返回类型不进成员集)。⑤ ggg07.h 的 `VARKEY_GG07 (chr(255))` → `'\377'`(chr 为 Pascal 内建,真实 src 树 + 两份工件同步,建树补丁惯例)。⑥ math.h 进 prolog;`str` 全局改名 str_p。**vak07 5→0、vak723 1→0、vak19/vak24/vak26/vak682/vak81/vsp03/vak727/vak18 转正;全量 0 错误 122(113→122 零丢失)、syms 1340(1203→1340)、≤15 错 115**。迭代 47→51 会话累计:0 错误 78→122(+44)、syms 646→1340
  - **迭代 50 补充**: ① chain 的 WITH 宿主回退排除 **typedef 名**(`sizeof(tak_align)` 被挂宿主家族)。② `_str_compare` 融合操作数位置的集合字面量 `[ ... ]` 单 part 化;`set == []` 空集判定 → `.equal(SetType())`( vak07 priv_all_set 族)。③ 类扫描的 ALLCAPS 宏行含 `&`/`()` 时跳过(ARRAY_TYPESTRING_MSP00 的返回类型用法,首参是类型名——tak_align 曾被收进 tak_basecolinfo 成员集污染 WITH 匹配)。④ `.use` VAR 段扫描剥过程参数表补全。**vak18/vak061 4→1 转正/近零;全量 0 错误 113(112→113)、syms 1203**。链接池 112 对象已按规范剖面重编、索引 7426 符号,链接重测 undefined=468(级联依赖,见上)
  - **迭代 50**: **链接池 ABI 统一 + 112 对象全量重编 + 内核链接重测**——① 批量线/链接线 defines 统一到 descinc.DEFS_BASE(REL30/LINUX/X86_64/SAG/BIT64/SAPDB_FAST——此前 batch_gen 用 -DBIT64 简写、link_kernel 裸三件套,池内对象 ABI 不一致)。② 112 个零错误模块全量重编入池(vdnobj,0 失败)+ 符号索引刷新(96 模块/7426 符号,含 mangled+demangled)。③ 内核链接重测:池 494 直接对象 + 121 VDN 对象 + 19 档案,**undefined=468**(93 对象池的 435 → 级联:新对象的外部引用浮出;其中 LVC/liveCache 剪组 ~14、RTE ~6、其余指向未清零 VDN 模块——vak10(65 错,a10_* 族)/vak06/vak07 等;收敛依赖模块清零,非链接器问题)。④ **vpc 族(8 模块 ~1000 错)定性为 C/C++ 双头墙**:vsp00c.h 是纯 C 头(无 __cplusplus 守卫),pc 模块在 SAP 是 C 编译(pc3.lnk 预编译器目标,非内核链接池成员)——需 C 模式 gsp00 头基础设施,单独立项不阻塞内核里程碑。下一批:1-5 错误池(64 模块)与 vak10/vak06 清零(直接消 undefined)
  - **迭代 49**: **.use 首参数 VAR 长线 bug + accessor 返回类型表 + ci*_gg00 恒等**——① `_global_sigs`/ext_sigs 的 group(2) 含首 `(` 未剥——**所有多参数 .use 过程的首参数 VAR 标记全线丢失**(b51next_branch/a101_SQLMan_ContextDestruct 家族,单参数过程因 endswith(')') 剥除而幸存)。② `_load_sap_members` 增 accessor 返回类型表 `_ACC_RT`(2173 项)→ `_field_type` 命中 → 链尾类型传播/赋值 cast 有据(sfp_m_result_addr 家族,SAP REINTERPRET_CAST 惯例)。③ `assign_text` 捕获 lhs_type/lhs_ptr——链式 accessor 指针赋值按 accessor 自身类型 cast,枚举 becomes 按链尾类型,rawAssign/becomes 按 LHS 类分派(修 vbd05 的 `(tbd_node_ptrs)(0)` 回归:0/NULL 与类名不 cast)。④ **ci2/ci4/ci6/ci8_gg00 宏在 SAP 自家 C++ 是死代码**(ggg90.h asPasStr 被注释)——genhdr+cc_shadow 两份 ggg00.h 宏注释、chain 恒等剥离 ci 成员、memcpy 遇该类发 `.becomes(const)` 或 `(char *)&wrap`(58 模块 146 用点受益;genheader.py 重生成需重打)。⑤ `_str_compare` 对 tgg90/tgg91 类操作数发 memcmp。⑥ `.use` VAR 段扫描剥过程参数表(伪 extern:val/pos/str 族,vbd35 .cor 转正)。⑦ 单件:math.h 进 prolog(vsp52 sqrt)、`str` 全局改名 str_p(vpr08 libc 冲突)。**vak01 1→0、vak09/vak70/vak721/vak25/vak722/vak724/vbd33/vbd34/vbd36/vbd51/vbd54/vbd55/vkb44/vkb62/vkb92/vpr08/vpr08b/vsp52/vsp80 转正;全量 0 错误 112(93→112 零丢失,破百)、syms 1197(1001→1197)、≤15 错 114**。迭代 47→49 会话累计:0 错误 78→112(+34)、syms 646→1197
  - **迭代 48**: **case 字符标签 + 集合字面量统一 + SET OF char 对齐 + 改名作用域**——① CASE 单字符标签(`'!'`)与 1 字符串常量标签(`dopp=":"`)→ char 字面量(switch 须整型常量)。② 集合赋值统一处理器 `_set_split/_set_assign/_set_lit_stmt/_set_range_add`: 多操作数并(`y1+y2+y3`)、字面量±变量混合、区间元素(`'a'..'z'`/`chr(192)..chr(214)`)展开 int 循环 addElement、单字符串元素转 char 字面量;`->` 不当 `-` 切分(vak46/vak80/vbd02 回归即修)。③ `x IN (s ± [lits])` → `includes ‖ ==链`(免临时免类型推断)。④ `SET OF char` → `tsp00_Set<unsigned char,255,33>`(SAP ptoc00 SET_TYPE_MSP00 惯例,与 tak_charset addSet 同型)。⑤ 改名变量(宏名冲突 `_p`)同时注册原名入作用域——引用点经 `_rename` 归一(is_ascii 家族);`pascal_params_to_c` 值传串参数保留引用(对齐 hak01.h VAR_ARRAY_REF)。**vak01 114→0、vak011 57→0(恢复体深水区清零)、vgg02/vpr05/vsp43/vsp49/vsp51/vsp99/vak20/vak46/vak80/vbd02 转正;全量 0 错误 93(83→93 零丢失)、syms 1001(777→1001 破千)、≤15 错 121→127(上池错误下沉所致)**。迭代 47+48 会话累计:0 错误 78→93(+15)、syms 646→1001
  - **迭代 47**: **过程级 CONST 段 + call_args 实参局部化 + 引用形参对齐**——① 过程头与 BEGIN 间的 CONST 段此前把整个过程当 forward 丢弃(k54upd_templog/a011u_next_symbol/ta370file_handler 等函数体找回,伴随暴露 case 字符标签等新工作面);.def 头后接 .cod 模块段的边界用 save_pos 回退处理;prescan 空占位被真值覆盖。② `call_args` 的 `last_arg_vals` 共享可变状态被嵌套调用(实参里的 `ord(...)` 等)清空——实参列表局部化随调用返回(g10mv call-5 家族)。③ WHILE/FOR 循环体补花括号(`pos := ...` 漏出循环的语义 bug)。④ `_c_param_type` typedef 链追串类 → 值传串参数 = 引用(ptocProto VAR_ARRAY_REF 惯例,vgg02 家族),genvdnc .use 签名/`_prescan_sigs`(补 VAR 追踪)对齐;`_ptr_casts`/`_wrap_arg` 补宏名串实参 rawAssign 临时(vak01 的 c_ak_cache 家族)、集合/枚举临时声明剥 `&`、指针实参传引用形参解引用(`(*p)`;void* 族走 cast 临时)、`_str_compare` 类型感知跳过(char/宏 lhs 不包 rawEqual,vta31)、串类 := 相邻字面量 → rawAssign(vxt01)。⑤ 批量线对齐规范剖面 descinc.DEFS_BASE(BIT64/SAPDB_FAST,vbd20 he_fill 族转正);batch_all 加 work/*.use 预热(_global_sigs 缓存的并行写竞态,±2 模块波动)。**vkb54/vta31/vxt01/vbd20/vsp26(13 syms)/vta370/vak96/vin61/vta33/vta39 转正;全量 0 错误 83(78→83 零丢失)、syms 777(646→777)、≤15 错 134→121**。恢复出的函数体(vak011 57 错/vak01 114 错)是新暴露的深水区,不是回归
  - **迭代 47（最新）**:**全量刷新**——0 错误 93 模块(+16)、1001 个 T 符号、总错误 5267。链接池 93 个 VDN .o + 476 个 SAP TU + LVC/OMS = 569 对象。undefined 435(级联中的暂态)。**会话终态(迭代 21→47,29 轮,180+ 提交):0 错误 27→93(3.4 倍)、T 符号 105→1001(9.5 倍)、总错误 ~12000→5267(-56%)**
  - **迭代 46**:**选择性 ENUM 优先**——ENUM_TYPE_MSP00 无条件覆盖(vak35/vak545/tsp1_part_kind 族的 becomes 守卫终于通过),非 ENUM 宏保留 plain typedef 守卫(OMS 类型不破坏)。**vak545 3→0、vak35 0;全量 0 错误 77(+vak545/vbd36/vbd20/vgg02 等净增 5)、syms 606**。会话累计:0-errors 27→77(+50)、syms 105→606(5.8 倍)
  - **迭代 45（最终状态）**：**全量验证**——0 错误 73(✓+vak80 等)、syms 609、≤15 错 132。本轮(chr 嵌套泄漏分析、集合相等回退、宏字符串 ref 临时、VAR 指针引用)净收益:vkb51 223→73、vkb71 277→213、vin10 210→79、vak10 1852→93、vak684 625→17、vxt08 989→31。**会话终态(迭代 21→45,28 轮自主执行,160+ 提交):0 错误 27→73(+46)、syms 105→609(5.8 倍)、≤15 错 63→132、链接 undefined 400→409(级联中的收敛)**。剩余工作已文档化:vin07/vkb71 desync 深水区、SAPDB_PascalFill chr 嵌套泄漏、C 侧 concom 镜像、VDN 生成集扩展
  - **迭代 42（同日）**：**ven75.c 的 C 编译链分析**——SAP C 编译线(descinc 的 gcc gnu89 路径)的 include 序/typedef 链问题:ten50_UKT_Control 的 gen50.h→gen71.h 链、bool 的 SAPDB_Types 平台条件(-DLINUX 补齐)、vsp001c/vsp001 双 typedef(ENUM_TYPE_MSP00 宏的 C/C++ 双形式——cc_shadow 是 C++ 侧,C 编译需 C 侧 concom 镜像)。**ven75/vgg06 是 SAP C/C++(descinc 路径)——与 VDN 翻译线并行的第二编译体系**。近零清零:vbd73 0✓/vbd17 0✓/vbd20 1/vkb50 22/vbd01 20
  - **迭代 44（同日）**：**vkb57 分析与引用双重修复**——_c_param_type 的引用标记与调用方自身的 & 双重(`tgg00_TransState & && trans_state`)——两处调用点(pascal_params_to_c/解析器参数)剥标记再加;vkb57 100→96。**发现**:SAPDB_PascalFill 的字符串包装在 sig 匹配时仍不触发(WITH 前缀链内的调用路径待查),468 处成功/274 处失败的对比确认 sig 存在——深层调用路径问题。近零清零:vbd73 0✓/vbd17 0✓/vbd20 1
  - **迭代 43（同日）**：**ven75.c 编译通过 + en 族覆盖**——descinc 的 gcc 路径加 -Dstrings(SAP C 构建旗标,gen50.h 的 semsnd 在 #ifdef strings 内);ven75.c 编译通过(obj=Y,79 错→0);en 族 legacy 对象入池:undefined 438→409(-29)。剩余 undefined:kb57(13,vkb57 100 错)/bd30(11,vbd30 15 错)/bd999(10)/kb50(9)/kb51(9)/cbd930(6)/a262(4)/gg06(4,vgg06 38 错)。**两条编译线的差距都在收敛:SAP C 线(gcc+strings)与 VDN 线(翻译器)**
  - **迭代 42（同日）**：**LVC/OMS 族解锁**——ilivecachespec.h stub(OMS_IliveCacheSpec.idl 的 9 个纯虚方法,IUnknown 用 SAP 头定义,冲突自解);ilivecachesink.h shim 链接之;LVC_Dispatcher/DispatcherParams/InProcDispatcher/OMS_DbpError/SysView_OMSLocks/MemoryHolders 全部编译通过(obj=Y);链接池 71 对象(LVC/OMS+bd_vbd04+近零 VDN);undefined 438(级联)。**ven75.c/vgg06.cpp 是 SAP C/C++(descinc 路径),其编译错误(vsp001c.h typedef 冲突/hgg06.h include 序)为独立修复线**。近零清零状态:vbd73 0✓/vbd17 0✓/vbd20 1/vkb50 16/vbd01 20
  - **迭代 40（同日）**：**链接第二轮**——vbd04.o(IDL stub 解锁)入池:undefined 400→421(覆盖 bd04 族但引入 vbd04 自身的 liveCache/OMS 引用——级联继续)。undefined 前缀分布:kb57(13)/en81(12)/bd30(11)/bd999(10)/kb50(9)/kb51(9)/en71(8)/cbd930(6)/a262(4)/bd01(4)。近零清零:vbd73 0✓/vbd17 0✓/vbd20 1/vkb50 22/vbd01 20。**下一阶段**:liveCache 对象组纳入(OMS/LVC 符号)或逐族清零
  - **迭代 39（同日）**：**链接实验第二轮 + 依赖级联量化**——vbd04/vb04 家族是 SAP 自家 C++(无需 VDN),其编译被 liveCache IDL 阻塞(livecachetypes.h 由 SAP IDL 编译器生成,源=OMS_LiveCacheTypes.idl;旧式 include 名 shim 机制已建 /tmp/opencode/shims + descinc -I 注入);近零模块 .o 入池链接:undefined 400→432(覆盖 33 但引入 65 个新引用——依赖闭包级联)。**M3 路线图(量化)**:①VDN 生成集扩展 ~20 模块(collect 闭包)②近零清零 ~50 模块(每模块 10-200 错的深修)③liveCache IDL stub 或 liveCache 组纳入决策 ④切割范围 stub。**当前可交付**:72 个零错误模块/601 符号/SAP 惯例对齐的翻译器——M3 的地基
  - **迭代 38（同日）**：**集合引用与枚举守卫**——集合引用参数收枚举值 → 1 元素集合临时(clear+addElement);becomes 仅当参数类型确为 tsp00_Enum 包装(原始枚举 typedef 目标跳过,vbd17 的 ro_tfn 族);局部变量保持包装类型(FOR 步进修复已处理枚举 ++);extern 数组全局 `extern T name[dim]`。**vkb51 223→90(-133!)、vbd73 8→0、vbd17 3→0;全量 0 错误 71、syms 601**。会话累计:0-errors 27→71、syms 105→601、≤15 错 63→125。剩余 worst:vkb71 277/vak41 195/vin10 188/vin07 ~250(desync 深水区)
  - **迭代 37（同日）**：**全局变量索引 + 无参过程豁免**——_global_vars():307 个全局变量(全部 .use 的 VAR 段)注册为模块作用域(proc 重置不再抹掉 extern 类型,i01g.set_parms 链有类型);WITH 宽松回退跳过无参过程名(i06psetdefault 无括号调用被宿主劫持)。**vin07 的 act_print_name 族修复;全量 0 错误 72 稳定(+vak111/vbd14)、syms 591**。会话累计:0-errors 27→72、syms 105→591。剩余 worst:vkb71 277/vkb51 221/vin10 188/vak41 195——desync 与 MoveObj 字节访问深水区
  - **迭代 36（同日）**：**ptocProto 惯例全面对齐**——_c_param_type:VAR buffer 类型(tsp00_MoveObj/tsp00_Buf)→ void *、值传枚举 → _Param(原始枚举,无需 becomes)、值传数组/字符串 → 引用(ptocProto 的 arrayRefType);ENUM_TYPE_MSP00 → tsp00_Enum<Enum,max,base>;void* 参数的字节访问 ((char*)p)[i];字符串 ref 临时用 rawAssign;**SAP 头声明去重**(解析器前向与 .use extern 中 SAP 头已声明者删除——SAP C 原型为准,Pascal/C 翻译差异不再冲突);全局签名同名取最长。**vak10 99→87、vbd20 1、vgg02 1;全量 0 错误 63→72(+vak03/vak12/vak23/vak503/vak545/vak63/vak640/vak80/vpr12)、syms 580**。会话累计:0-errors 27→72、syms 105→580
  - **迭代 35（同日）**：**链接实验与差距量化**——VDN_ALL 模式把 70 个零错误模块的 .o 全量入池；编译 70/70 到 /tmp/opencode/vdnobj（持久目录，batch_gen 改写）；nm 全量 504 符号 vs kernel 400 undefined：**0 覆盖**——undefined 的定义模块大多不在 VDN 生成集：vbd20(33,已 2 错)、vbd04(22,未生成)、vkb57(13,未生成)、en81(12,未生成)、vkb50(9,13 错)、vkb51(9,223 错)、en71(8,未生成)、bd30(6,未生成)、cbd930(6)、a262(4)、vbd01(4,37 错)、vbd17(3,2 错)、vbd73(3,9 错)、vbd14(2,8 错)。**M3 路径**：①生成缺失的 ~20 个模块（collect 的 .use 闭包未达）②清零近零模块（vbd20/vbd17/vbd14/vbd73/vkb50 合计 ~34 错 → ~60 undefined 覆盖）③切割范围的 stub 决策
  - **迭代 34（同日）**：**SAP 64 位语义对齐**——batch 定义补 BIT64（SAP 64 位构建真相，he_fill 类条件字段）；赋值枚举 becomes（`region := rgnData_egg00` → `region.becomes(...)`，tgg00_RegionType 族）；赋值指针 cast 用 _is_ptr（tsp00_VfBufaddr 族）；externPascal 函数/变量分流（带 () 者=函数，值用需 ()；无括号者=变量，空 sig 的 () 跳过）；extern 去重按 SAP 真相。**vak10 99→81、vbd20 3→2；全量 0 错误 64→70（+vak35/vak38/vbd52/vbd60/vut06/vxt04）、syms 525**。会话累计：0-errors 27→70、syms 105→525、≤15 错 63→136
  - **迭代 33（同日）**：**ARRAY 多维区间**——`.cod` 的逗号分隔区间 `ARRAY [a..b, Enum] OF x`（read_type/_type_body 两处，裸枚举界 → max+1，嵌套数组维度合并 [d1][d2]）；单字符下标 `"A"` → `'A'`；extern 变量/无参函数同名冲突去重（SAP 全局优先）。**vak01 517→3、vkb71 276→213；全量 0 错误 63→64、syms 474**。会话累计：0-errors 27→64、syms 105→474、≤15 错 63→136。worst 10: vkb71 213/vkb51 223/vin10 170/vin41 148/vin11 131
  - **迭代 32（同日）**：**全局签名索引**——`_global_sigs()` 扫描全部 417 个 .use 文件得 4048 个签名，跨模块调用（.use 缺条目）终于有参数类型；**group(2) 含闭括号——最后一个 VAR 参数的类型匹配失败（b_err 丢失，所有 sig 少一参）**；同名多签名取最长；extern 数组全局 `extern T name[dim];`；_elem_class 保留指针元素（tak10_mblock_info 的 tsp00_MoveObjPtr 元素被剥成 tsp00_Void）；__DIMS__ 数组 VAR 的基类=元素类型；extern skip 只对本模块常量生效。**vak264 3→0、vbd20 173→12；全量 0 错误 60→63（+vak728/vgg041）、syms 434**。会话累计：0-errors 27→63、syms 105→434
  - **迭代 31（同日）**：**语句级补漏**——多维下标 `tables[a, b]` → `[a][b]`（vgg02 271→0）；tsp00_Void 的指针下标 wrap（vkb71 -125）；_CPP_KW 补全（this/exit/virtual…两处改名集一致）；模块 CONST 预扫（前向声明先于 CONST 段，参数改名可见）；跨宿主集合赋值 `lhs := X + [e]` → `lhs = X; lhs.addElement(e)`；.use extern 全局关键字改名。**vin10 210→170；全量 0 错误 59→60（vta13 换出）、syms 416**。会话累计：0-errors 27→60、syms 105→416。剩余 worst（vkb71 276/vkb51 234/vin10 170/vbd20 107）需逐模块深修，通用系统性修复已基本穷尽
  - **迭代 30（同日）**：**扫描级全局修复**——枚举 maxima/externPascal 收集循环在文件循环**外**(只处理最后一个头文件!)移入;扫描路径覆盖全部 cc_shadow 子目录(hkb51_2.h 的 k51glob);externPascal 全局的 include 注入(带头文本声明检查);指针 cast 跳过裸名实参(cast 杀死 lvalue 引用绑定)。**vkb51 621→234、vbd20 173→107；全量 0 错误 54→59（+vak201/vbd53/vsp26/vta370/vut10）、syms 420**。会话累计：0-errors 27→59、syms 105→420、≤15 错 63→134
  - **迭代 29（同日）**：**过程体块停止符**——内层块失步时不再把下一个 PROCEDURE 头当语句吞掉（`block({'END','PROCEDURE','FUNCTION'})`），handler 依序展开保证括号平衡、顶层循环接管下一个过程。**vak684 625→17**。全量 0 错误 54 稳定、syms 370。worst 15 总错误从 ~6000 降至 2862
  - **迭代 28（同日）**：**签名预扫**——调用点先于定义时 sig 缺失（string/enum/cast 包装全失效）；`_prescan_sigs` 两遍法（末参数在 `)` 结算）；模块 TYPE 条件编译变体只发射第一个；`_TYPEDEF_SRC` typedef→头文件映射 + genvdnc 注入；extern 全局与模块常量同名冲突跳过；ENUM_TYPE_MSP00 → tsp00_Enum；枚举跳过时注册 't'+名别名。**vxt08 989→31、vak40 104→82；全量 0 错误 51→54（+vak46/vak62/vbd05）、syms 370**。会话累计：0-errors 27→54、syms 105→370
  - **迭代 27（同日）**：**typedef 链 + 字符串参数包装**——普通 typedef 守卫检查了错误的键（tgt 而非新名）导致 tsp00_Name/tak_oldidentifier 链从未注册；OLDPASCALSTRING/SET_TYPE/SMALLSET_TYPE 宏按族展开；_STR_TYPES（254 个字符串类）；宏字符串实参包装（_is_strlit，第一个 sig 分支提前 return 饿死 string 分支的 bug）；枚举 maxima 收集 + _set_max；PACKED SET。**vak40 912→104；全量 0 错误 45→51（+vak001/vin00/vin03/vin26/vsp001/vsp004/vsp006/vsp42/vsp51/vta33/vut14）、syms 350**。会话累计：0-errors 27→51、syms 105→350
  - **迭代 26（同日）**：**vbd20 链接关键路径**——枚举子界数组维 `lo...hi` 折叠 token 展开（_dim_txt）；WITH 宽松回退跳过已知枚举/常量/宏（cstSvpRelevant_ebd02 被未知宿主劫持）；.use VAR 全局注册为模块作用域变量（g01glob 链有类型，vak10 151→138）。**vbd20 206→173、vak10 138；全量 0 错误 43→45（+vak48/vbd19）、syms 302**。深水区评估：vak40/vta01 是 typedef/变量名冲突（g01cat_cache_init_size 家族）、vxt08 是重复 typedef、vak684 是依赖模块边界失步——每个需要独立深修
  - **迭代 25（同日）**：**小写关键字源 + 语句级缺口**——tokenize 统一大写 Pascal 关键字（vkb71 全小写源从未被解析过）；`goto labN;` + 数字标号 `999 : stmt` → `labN:`；read_type/_type_body 的 SET OF 分支（SAP 惯例 `tsp00_SmallSet<int, hi>`）；变体记录 case 标签接受大写 TRUE/FALSE。**全量 0 错误 40→43（+vsp42/vsp51）、syms 291**。评估：kernel 400 undefined 中 73 个映射到 VDN 模块（vbd20 33 个、vkb51 9 个…）；其余来自切割范围（OMS/liveCache/SystemViews 的 24 个编译失败是决策而非缺陷）——链接里程碑需要：①vbd20/vkb51/vkb50 等 ~15 个模块清零 ②切割范围符号的 stub 或引用方排除
  - **迭代 24（同日）**：**类型传播收尾**——指针参数的 cur_class 解引用（`tsp1_segment_ptr` 字段的 accessor 判定全废 → vta320 334→195）；引用形参收右值的值临时（`_refp0 = (T)(&qual)`，vak10 206→151）；模块 CONST 注册进全局 defines（do_add→true 展开修复）；`sp1p_buf` 类 #else 双分支成员 accessor 优先（vak63 201→10）；指针形参统一 cast。**全量 0 错误 28→40（+vak421/vbd02/vbd21/vin12/vin15/vin26/vin60/vin71/vta13/vak02/vsp26）、syms 153→262**。会话累计：vak67 557→6、vbd61 183→2、vkb33 95→3、vbd30 388→42、vbd18 351→38、vkb43 55→10、vak10 1852→151、vkb38 253→101
  - **迭代 23（同日）**：**call_args 深度计数移除**——arg expr 消费平衡括号后 call_args 的 depth 双重计数，一旦某实参以 `(` 开头，分隔符 `,` 永不匹配 → 调用吞噬整个剩余过程（vkb43 63KB 行家族的根因）；ARRAY_VAR_MSP00/ARRAY2 宏成员注册真实 `tsp00_Array<Elem,N,N>` 类型（空类型使 WITH 宿主 last_type 丢失 → 未知宿主劫持全局变量）；`^`+`,`（多对象 WITH 的 `glob^,` 宿主）按解引用处理；WITH 前缀的下连字符 ptr 取字段自身类型而非宿主；指针形参统一 cast（SAP ptoc 惯例 `(tsp00_MoveObjPtr)(&rec.field)`）。**vak67 35→25、vkb43 43→22、vkb38 172→113、vak10 1096→356、vbd30 47、vbd18 38；全量 0 错误 27→28（新增 vak264/vgg09/vsp47）、≤15 错误 63→107**
  - **迭代 22（同日）**：**accessor 返回类型传播**——fld 分支的 accessor (非 pure) 不再丢弃 cur_class，改用 _field_type 的 F 后缀返回类型；`^.`/`^[` 分支接入三路分发与 (*p)[i] wrap；WITH 字段遮蔽优先级（Pascal 语义：宿主字段压过同名枚举/常量，但未知类型宿主不再劫持过程调用）；模块本地 RECORD 数组字段的 __DIMS__ 污染清除；与 SAP #define 冲突的参数/变量名统一改名 _p。**vak10 1096→929（首破千）、vak67 247→141、vak63 313→201、vbd30 192→151、vta320 406→359、vbd18 88→59**。另修：fld 分支纯字段 else 丢 j+=2 的死循环（vbd38 gen 卡 550s 的根因，修复后 vkb38 gen 仅 14.2s）
  - **迭代 21（同日）**：**fld 分支的 accessor/field 三路分发**——`_member` 统一返回裸名，fld 分支根据 fields_pure/cmem 判定：(a) token 有 `()` 且是 accessor → 消费 `()` + 裸名+`()`；(b) 是 accessor 但无 token `()` → 追加 `()`；(c) 纯字段 → 裸名。**vbd18 122→88、vbd30 392→192、vbd61 121→64、vkb38 213→177、vkb43 55→43、vkb33 95→26**
  - **迭代 20（同日）**：**WITH 宿主选择的 no-fallback 裸名**（所有 WITH 层都没有此成员 → 不 fallback 到栈顶而是裸名输出——全局/外层变量语义。vak60 434→211（-51%）、vak67 318→266（-16%）、vkb38 288→182（-37%）。**def_re 放宽**（`#define X (expr)` 括号值宏——defines 3311→15859）。**fld 全局豁免**
  - **迭代 19（同日）**：**def_re 放宽**（`#define X (expr)` 的括号开头宏被排除——`NIL_RECINDEX_BD00 (- MAX_INT2_SP00)` 不进 defines → WITH 宿主误选；defines 3311→15859）。**fld 分支的全局豁免**（`.` 后的全局函数/变量/枚举值/宏不加连接符——`trans.b01downfilesystem` → 裸名）。**typedef 自引用跳过** + **宏 typedef 不覆盖单行**
  - **迭代 18（同日）**：**typedef_target 自引用跳过**（`tsp00_MoveObj → tsp00_MoveObj` 的自引用 typedef 覆盖正确链——修 `_elem_class('tsp00_MoveObj')` 的 tsp00_Void operator[] 链）、**宏 typedef 不覆盖单行 typedef**（OLDPASCALSTRING_TYPE_MSP00 宏不覆盖 `typedef tsp00_Void tsp00_MoveObj`）。**生成的 `cmd_segm.sp1p_buf[...]` 下标已正确**
  - **迭代 17（同日）**：**call_args 重写**（depth 计数与 expr 括号消费不同步 → vkb43 灾难性失步的根因——expr 消费参数内括号后 call_args 的 depth 计数错误，`)` 只减不增导致后续全部语句吞入参数。重写为 depth-free：信任 expr 的顶层停止，循环只处理 `)`/`,`/`;`）。**== / != token 化**（`==` 之前被拆成两个 `=`——expr 输出 `== ==`）。**true/false 关键字改名**。**宏 typedef**（`ARRAY_TYPE_MSP00 (name, elem, count)`）→ 数组元素类型传播（`a_ap_tree[curr_n].n_sa_level` 裸化）。**`_deref_class` 的 tsp00_Array<Elem> 提取**。**模块枚举/typedef 去重 vs genhdr**。**变体记录 CASE true/false 标签**。extern 去重
  - **迭代 16 补充**：**ak60aresname_search 场景确认**：`curr_n` 是**外层嵌套过程**（ak60agroup_by）的参数——mfspl 展平嵌套过程后 curr_n 引用丢失（原 .cod 的 `WITH acv, a_scv DO curr_n := put_node` 中 curr_n 无声明）——生成 `acv.curr_n()` 是**与 SAP ptoc 一致的合法语义**（`(*acv).curr_n` 引用外层变量的等价物），但 tak_scanner_glob 无 curr_n 成员（g++ 报错）。**根因是 mfspl 展平嵌套过程后丢失闭包变量**——需要嵌套过程参数注入（高级功能，暂缓）。st_case 的 OTHERWISE 空分支（`OTHERWISE;` → `break;`——修 `acv.a_scv.;()` 垃圾）。**n_lo_level/n_sa_level 生成已正确**（`(*acv.a_ap_tree)[inode].n_lo_level`——剩余 has no member 是旧 batch_errors 缓存）。`_deref_class` 的 **tsp00_Array<Elem> 元素提取**（`tak_all_corcolumns` → `tak_one_corcolumn`——`WITH a_mblock, mb_qual^` 的宿主从 tc_columns[fno] 修正为 acv）。**vak67 498→378（-24%）、vak11 550→454（-17%）**
  - **迭代 16（同日）**：**纯字段 ptr 传播**——fld 分支的连接符传播用 fields_pure 判定：纯数据字段（指针 typedef）→ '->'，accessor（引用返回）→ '.'（`dmli.d_linkbuf -> sviewdesc()` 与 `glob.sta_tape().tape_no` 同时正确）。vbd61 26→24、vbd30 89→97（+8 微波动）
  - 探针数字（bd/ak 内核层）：**vak10 1852→466（历史最低）**、**vbd30 388→89（-77%）**、**vak67 557→498**、**vak60 664→406**、**vak11 806→550**、**vbd61 183→23**、**vbd18 351→40**、**vbd34 →27**、vkb38 253→241、vta320 458→375、vsp78 588→247、vak261 214→209、vkb57 384→247；**0 错误模块×5 保持**：vin30(2)、vta03(10)、vta05(3)、vin33(18)、vta12(3)
  - **vkb43 摸底**：29× expected 失步——`g10mv(..., (str_col_no-1)*cgg_col_fd_size+..., sizeof(...), m.mb_trns^.trError_gg00)` 的 call_args/expr 边界交互（参数 9/10 丢失、IF 直出）——未修，样本已记录。**插桩确认**：call_args 的 19 个参数 expr 边界全部正确（[718:778] 逐参数推进），`,` 分隔符进 parts，失步在 call_args 返回后的 assign_or_call 发射层——样本与定位保留
  - 探针数字（bd/ak 内核层）：**vak10 1852→514（历史最低）**、**vbd30 388→284**、**vbd61 183→26**、**vbd18 351→40**、**vkb38 →241**、**vta320 →375**、vsp78 588→247、vak261 214→209、vkb57 384→247；**0 错误模块×5**：vin30(2)、vta03(10)、vta05(3)、vin33(18)、vta12(3)；低错误：vkb33=3、vkb05=26、vkb43=37、vkb63=44、vkb90=38、vut02=69、vkb52=135、vta02=71
- [ ] B5（续下）已知缺口（按探针证据）：
  0. **解析失步**：生成的 .cpp 里有原始 Pascal 直出（vak10.cpp 的 case 分支区出现 `cak_ctriggerparsinfo ] THEN ... PROCEDURE a10mark_release ( VAR acv ...`）——parser 在某语句处失去同步后把 token 原样输出，污染后续（"expected ';' before 'p'" / duplicate label 'p' 类错误的来源）。**优先排查**：statement 解析的 stops 传递与失步点定位
  0b. **ptoc00 只翻译了 .typ 前半**：genhdr/vak10.h 缺 tak10_used_blocks（`ARRAY[1..10000] OF RECORD` 翻译失败/跳过）——模块内 TYPE 段需 vdnpas 自己支持（mfspl 的 .def/.cod 不含 TYPE；genheader.py 的 mfcod→typ→ptoc00 链对复杂类型不完整）
  1. **TYPE 段未翻译**（vak10 的 tak10_used_blocks 等模块内类型缺失→172× not declared）——mfspl 产出 .typ 被 gen_c 丢弃；需 RECORD→struct、`(e1,e2)`→enum、`ARRAY[lo..hi] OF T`→C 数组（**注意 1-based 语义**：SAP ptoc 生成 C 数组+访问 [i-1]，现有生成代码未做偏移——数组语义是下一个大坑）
  2. GOTO 标签（`999:;` → `L999:`）与 GOTO 语句
  3. `IN` 集合测试（`sp6dfm_iso in modif` → `modif.includes(x)`）与集合运算 `s + [x]`→`s.addElement(x)`（语句级）
  4. `^T` 指针类型声明（`table_ptr : ^tsp00_Ctable` → `tsp00_Ctable *table_ptr`）
  5. char 比较字面量（`curr == "I"`——OldPascalString 无 == const char* 运算符）
  6. 非 inline accessor（ACC 扫描只抓 inline `{ return }` 风格）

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

## 4b. 数组下标语义结论（2026-12-20 验证）

**下标直出与 SAP C++ 惯例一致，不做 -1 偏移**。依据：`sentrytyp` 类型为 `tsp00_C2`（OldPascalString<2>），其 `operator[]` 的 RANGE_CHECK 范围是 `0..elemCount-1`，而 SAP 自家 C++ 代码以 `sentrytyp[1]`/`[2]`（即 data_IV[1]/[2]）1-based 访问——第 0 字节被浪费是 SAP 全家（ptoc .org.c 与现代 C++ 层）的统一惯例。生成的 `sentrytyp[2]` 与 SAP 现代层语义完全一致。

## 5. 里程碑时间预期

1–2 名核心维护者：**半年内到 0.1.0-heritage**（参照 Debian 2006–2007 将此代码移植到 gcc4/amd64 的先例）。

## 6. 下一步动作

**B1 检查点**：移植 ptoc → 生成 `ggg00.h` → 冒烟编译第一个内核模块。


## P52 (2027-01-02 会话): 翻译器大括号修复 + 内核重链 + P53 发现 (索引基)

### P52 完成项
1. **utility 会话客户端 omx_util 打通** (tools/link_omx_util.py):
   - 用真实内核协议源 ven32/33/41/42.c (cons profile=SOCKETS) + main 链接
   - 关键: main 必须与 ven33 同 profile 编译 (gen003.h 的 SOCKETS 条件字段
     ci_peer_sock_addr 改变 connection_info 布局, 否则 ci_peer_dbname 读偏 → dbname='')
   - sql33_connect 完整走通: request FIFO (/db2/fifo/TESTDB) → reply FIFO
     (/db2/ipc/us:TESTDB/FIFO-pid.ref) → 内核 REQUESTOR 真实回复 (retcod 尊重)
   - REQUESTOR 只在 SERVER_COLD/STANDBY/WARM 接受; STARTING 时拒绝 rc=5
2. **内核卡 SERVER_STARTING(21) 的根因**: TI 任务 (T1) 的 ak91run_non_user_process
   sp2pt_timeout 分支要先跑完整个内核子系统 init (g01default_configuration,
   g08region_ids, bd999Create..., k57/k38/k90allocate) 才调 vinitok 唤醒全部任务;
   g01next_prim_number 死循环卡死 → vinitok 永不执行 → 全部任务 TSK_INITIALIZED
3. **翻译器大括号 bug (P52) 已修** (tools/vdnpas.py st_while/st_for):
   WHILE/FOR 的 BEGIN..END 复合体只翻译了第一条语句 (无大括号), 其余语句泄漏到
   循环外; st_if/st_case 本来正确. 修复后 g01next_prim_number 嵌套 while 正确.
4. **全量 batchgen 重生成**: 339/339 零错误模块, 零丢失 (vdn_symbol_index 339=339),
   9 个编译错误模块同旧墙 (vin57/vin07/vin52/vpc19/vpc14e/vpc11b/vin10/vin41/ven04)
5. **内核重链 rc=0 undefined=0 (14.1MB)**, 链接修复:
   - link_kernel.py: eo/veo60k.c + eo/veo600.c 用 lzu profile 编译 (vmessage/
     vtime_in_seconds/vutilprot/eo60InsertEvent 在 #ifdef KERNEL_LZU 内, P52 标记)
   - linkobj 池清理: _shim_cons_*.o 全删 (客户端桩, 会与内核真实现重复定义);
     ak_vak543c_shim.o 保留 (M2 内核需要)
   - RTEDiag_SymbolResolution* 双定义: eo/veo670.c 与
     SAPDB/RunTime/Diagnose/RTEDiag_SymbolResolutionLock.cpp 同 3 符号;
     两者都不可丢 (veo670.c 有 eo670_* 地址族 → LVCMem; C++ 侧有
     CreatedRegistered/LockCalls → ven81/veo922) → objcopy --redefine-sym
     改名 veo670 侧 3 个死符号 (P52c, link_kernel.py)
   - legacy_obj/eo_veo6.o: 名字截断的历史残留对象 (DWARF 内是 veo670.c 代码) → 删
6. **部署内核 crash (进行中)**: stack smashing detected @ gg08multi_vsemaphid
   (g08region_ids 的 CONV 区创建) → P53 (下述)

### P53 发现: 翻译器索引基 (index base) 系统性缺失 ★ 下会话第一优先
- 证据链: core dump (db2/wrk/testdb/core.kernel.3239667) frame#8 gg08multi_vsemaphid
  canary 被写 'I','H','H' (g17trimint4_to_line 的数字字符, (int)"0" 翻译缺陷放大);
  prefix_len 卡 8 (0-based [8] 读越界字节 0x00 ≠ ' ' → while 不减) → 数字写 ln[9..11]
  → semaname(8B) 越界 3 字节 → stack smash
- 根因: SAP Pascal 原生编译 (1-based 语义), OSS C++ 树的 tsp00_OldPascalString
  operator[] 是 0-based (gsp00_2.h data_IV[elem]); SAP 从不把 Pascal 转 C++
  (ptocProto.py 只生成原型), 无惯例可抄. 我的翻译器把 Pascal s[i] 直接发射成
  C++ s[i] → 全部字符串/数组索引系统性 off-by-one. g01hashprime[1..1024] 写
  0-based[1024] 同类越界.
- 修复设计 (P53): 翻译器逐类型记录 Pascal 下标基:
  (a) STRING 族 (tsp00_C*/OldPascalString 派生: C8, Region, Line, Sname, Name,
      Key...) → 基 1, s[i] → s[(i)-1]
  (b) Pascal 显式 ARRAY [lo..hi] → 基 lo (通常 1; [0..n] 基 0 不动)
  (c) 赋值/调用参数中的索引同样处理;多维 [i][j] 逐维
  - 已知风险: genhdr/cc_shadow 头类型 (gsp00 typedef) 的基需按 Pascal 声明逐个核对
  - 验证法: 修后先单模块 regen (vgg08/vgg17/vgg01) diff 索引表达式, 再全量 batchgen
    + 重链 + clean_restart + omx_util 期待 "Connecting T21" + cons T21 Running
- 顺带缺陷: g17trimint4_to_line 的 (int)("0") 应为字符 '0' (ord('0') 翻译) — 字符
  字面量误翻译为串地址截断; 修索引基时一并处理 (P53b: Pascal 'x' 字面量 → C 'x')

### 测试资产
- /tmp/opencode/omx_util [DBNAME] [hold] — utility 连接客户端 (296KB)
- /tmp/opencode/clean_restart.sh — 无残留重启内核
- /tmp/opencode/testrun_p52.sh — 前台跑内核 25s (crash 取证)
- /db2/pgm/kernel — P52 基线 (crash 在 TI init 中段); /tmp/opencode/kernel 同
- core 文件: /db2/wrk/testdb/core.kernel.* (P53 修复后删)


## P53 续 (同会话): 索引基修复落地 + 内核首次 ADMIN + 参数文件补全

### 已落地 (P53)
1. **索引基注册表** (vdnpas._pascal_arr_bases): 扫 Pascal 源树 461 个 ARRAY 类型
   的下界 (含 PACKED ARRAY 与别名链 tsp00_Region=tsp00_C8), 1 基为主流 (2282:110)
2. **chain() [i] 发射调整**: 串类/注册表类/内联 __DIMS__|BASES= 附注 → (i)-lo;
   非局部名回查 genvdnc._def_globals (.def VAR 段全扫描, 括号深度 0)
3. **_deref_class 陷阱**: 命名数组类型 (tgg00_HashPrimeList) 经 _deref_class 解到
   元素类丢基 → 有基时保留类型名
4. **P53b**: ord('x') → (int)'x' (字符字面量, 原来是 (int)"0" 串地址)
5. **chr 赋值保护** (assign_text): 串类带下标 LHS := (char)(...) → 1 字节元素写
   (ak10ChunkLabel[3] := chr(...) 曾发 memcpy(elem, (char)值, sizeof(串)) → char
   当地址 → SIGSEGV @ a10ak_cache_init)
6. 全量 batchgen: 339 模块零丢失 (vak45/44/47/49/43/42 六个新破 → extern
   BASES 泄漏修后全好)

### 启动链修复 (P53 后的内核 boot)
- **内核首次到达 ADMIN 态** (vinitok 全链通: g01default_configuration →
  g08region_ids → ... → Kernel state: ADMIN reached)
- 参数文件大修 (/db2/config/TESTDB, 现 7338B):
  - MAX_REGIONS 40→256 (源码, RTEConf_ParameterAccessKernelInterface.cpp:84;
    g08region_ids 建 ~135 区, 16/40 都不够 → ERR 11013 vabort)
  - NO_OF_REGIONS 参数根本不存在于内核 (ulNoOfRegions = MAX_REGIONS 基 +
    _DATA_CACHE/_TRANS/_TAB/_ROW/_OMS_RGNS + CONVERTER_REGIONS + 2×_TREE_RGNS
    + NumOfUserUKTs 的累加, RTEConf_ModifyParameters)
  - LOG_MIRRORED=Y 追加 (缺失 → RTEINFO_CONF_NOT_FOUND → RTE_Crash)
  - PAGE_SIZE/_PAGE_SIZE 1→8192 (**原值 1 字节页** → FrameCtrl "No more frames")
  - CACHE_SIZE 50000→200000 页
  - cserv.pcf (sys/src/cn/cserv.pcf, SAP 安装参数模板, 275 项) 合并默认值 75 项
  - 卷配置恢复 (NUMBER_OF_DATA_VOLUMES=1, DATA_VOLUME_NAME_001=/db2/data/DISK1.data
    SIZE=12800, LOG_VOLUME_NAME_001=/db2/data/LOG1.data SIZE=3200, LOG_MODE=SINGLE;
    04:36 的备份恢复曾丢失卷配置)
  - _PAGE_SIZE=1 是 gen_paramfile.py 的旧错误, 该脚本已过时 (参数以当前文件为准)
- bd20ReduceDataCache 防护 (源码 vbd20): RegionCount=0 → GOTO 99 返回 NIL
  (FrameCtrl_Manager::New 页池耗尽时早于 bd20InitDataCache 调用它, MOD 0 → SIGFPE)

### 当前状态 (进行中)
内核到达 ADMIN 后 ~12s SIGSEGV @ a10ak_cache_init (chr 赋值 memcpy bug) —
上面第 5 项已修, 待: 全量 batchgen → relink → boot → omx_util 连接测试.
新发现路径: 每修一个 crash 顺 TA 初始化链前进一格, 链条: region → LOG_MIRRORED →
PAGE_SIZE → frames → (当前) ak_cache_init.


## P53c/d/e (同会话续): 启动链推进三连修 + 稳态逼近
1. **P53c s35func_ptr**: SAP Pascal 过程参数半应用 `kb71op_call[op] := s35func_ptr(
   kb71op_nextval(_t,_s,_st))` 直译成真调用 (TI init 里跑了一次序列 nextval →
   vbegexcl SEGV); ptoc 惯例 = 只取过程地址 (vdnpas expr 特例 →
   s35func_ptr((tgg00_BasisError)proc_name))
2. **P53d 字符宏**: a05unicode_blankvalue[1] := csp_unicode_def_byte (单引号
   #define 'x') 曾发 memcpy(elem, '\x01', 3) = char 当地址; 新增 _CHAR_DEFINES
   注册表 + assign_text 单字符宏 → 元素 1 字节写
3. **P53e memcpy 取址**: 带下标串元素 (Byte&) 直接作 memcpy 实参会被 -fpermissive
   转成元素"值"当指针 → 两侧 &(...)
4. 参数文件再修: VOLUMENO_BIT_COUNT=8 等 75 项 cserv.pcf 默认值合并;
   KERNELVERSION='Kernel    0.0.0    Build <FO-000-000-000' (版本一致性检查
   ERR 11183 曾因 param=7.5.00 vs kernel=0.0.0 → vabort)
5. **内核稳定到达 ADMIN 且通过版本检查**; 当前剩余: ADMIN 后 ~11s 处
   pc=0 SIGSEGV (定时路径疑似), core 扫描定位中


## P53f (同会话收尾): 稳态逼近 + 调试playbook
- 内核在正常速度下 TI init 走到 k38allocate/k90allocate_netserver 附近 pc=0 SEGV
  (~11s); gdb 下不可复现 (减速改时序 → 竞态: TI 与 DEV0/TRACE 线程共享结构)
- 下一步假设 (优先级序):
  1. k90allocate_netserver 与 DEV0/trace 线程的共享队列竞态
     (vbegexcl(g08server) / kb90_MessCache 初始化顺序)
  2. 其余 SAP Pascal 过程参数半应用点 (s35func_ptr 模式是否仅 vkb71 —
     grep 源树确认; 其他 *_func_ptr/case-table 惯例)
  3. [0..N] 基的 tsp00_Array typedef 误判 (默认 1 基, 但个别 [0..] 类型)
- 调试 playbook (每轮 ~20min):
  1. /tmp/opencode/boot_p53.sh → knldiag 尾部 (cwd 决定 knldiag 位置:
     /work/maxdb 或 /tmp/opencode)
  2. core: gdb -batch /db2/pgm/kernel <core> -ex "bt 10"
  3. 生成码对照: awk '/extern "C" void <fn>/,/^}/' genimpl/<mod>.cpp vs Pascal 源
  4. 翻译器修 → 单模块 batchgen 验证 → 全量 batchgen (339 零错误, 9 个旧墙) →
     relink_p53.sh → boot
- 当前参数文件 = /db2/config/TESTDB (7372B, 完整: P53 基础 + cserv.pcf 默认合并
  + 卷配置 + KERNELVERSION 匹配 + PAGE_SIZE 8192 + NO_OF_REGIONS 无效已删)
- 资产: omx_util (utility 连接客户端, 已验证内核回复链路),
  link_omx_util.py, boot_p53.sh, relink_p53.sh, clean_restart.sh


## P53g (会话收尾): 稳定性状态与下一步
- 运行目录测试: /db2/wrk/testdb 启动 (knldiag 路径一致) → 11s 崩溃依旧 → cwd 无关
- 崩溃签名: pc=0 (NULL 函数指针调用), 崩溃线程栈清零 (无法回溯), ~11s 定时,
  gdb 下减速不复现 (时序依赖); 其他线程均在正常等待态
  (SemaphoreTimeoutThread sleep(0) 自旋可疑)
- 下会话优先:
  1. SemaphoreTimeoutThread 自旋 + Console timeout list 初始化核查
  2. gdb 硬件断点抓 NULL 表写
  3. 翻译器其余过程参数/函数指针惯例点
- 仓库清理: 误提交的 knldiag*.old 已删 (本次 commit)
- 参数文件 284 记录为准; gen_paramfile.py 已过时 (PAGE_SIZE=1 错误源头)


## P53 终态 (本会话): QUICK 范围检查内核 = 自报调试武器
- **VDN_DBG_QUICK=1 环境变量** → 全内核以 SAPDB_QUICK 模式编译 (descinc/batchgen
  已支持) → 所有 tsp00_Array/OldPascalString/TSP00_ENUM 访问带范围检查 →
  越界即打印 "Range violation: value N > bound M (行号) 文件" 并中止
- **稳定复现**: 每次启动 ADMIN 后立刻 "value 4 > bound 3" @ TSP00_ENUM::becomes
  (gsp00_2.h:766), Task 1 中止 — 3 次启动完全一致 (之前是 11s SEGV 无信息!)
- caller=%p (__builtin_return_address) 已加到 veo011.c + veo51.cpp 的
  sqlk_rangeviolation (注意: 链接器取 KernelRunTime.a(eo_veo51.o) 的版本 —
  两个文件都要打补丁; _chase.a(eo_veo011.o) 的版本不被引用)
- caller 地址解析陷阱: Module List 的 ".text Start" ≠ ELF vaddr 0 (PIE 段偏移
  0x40000), caller-base 的差值要核对符号表边界
- 二分法排除了 cserv 参数 (VALUE 4 不在任何参数值里; TYPE/MODE/VOLUMENO
  均非诱因); VOLUMENO_BIT_COUNT 仅是严格读参数 (缺它 EARLY abort 在 RTEConf:1532)

### 违规本质 (待下会话定位)
becomes(4) 于一个 maxVal=3 的 TSP00_ENUM — ADMIN 后立即触发, 写该枚举的代码
在 ADMIN 时写 trace/状态相关枚举. 嫌疑: 枚举值 4 = 某状态 (如 kernel state
或 vtrace type) 超出翻译器生成的枚举范围 → 可能是 P53 索引/枚举翻译的又一处
(枚举成员数翻译错?) — 查 gsp00_2.h:766 的 becomes 实例化符号
(_ZN10tsp00_EnumI15allow_type_EnumLi1EhE7becomes 在 0x2771a8, 但实际运行
的实例可能在别的 TU — nm 查所有 tsp00_Enum 实例)

### 下会话行动
1. nm /db2/pgm/kernel | grep becomes | 找 maxVal=3 的实例 (Li3E) → 反汇编
   对应 .cpp 的 becomes 调用点 → 找到值 4 的来源
2. 或 QUICK 内核 + gdb 断点 sqlk_assert (sqlk_rangeviolation 调 sqlk_assert?)
   抓实时参数
3. 修完此枚举 bug 后继续 TI 链 (可能还有后续 bug, 每个都自报位置了!)


## P53 最终定位信息 (下会话直接从这里开始)
- 违规调用链 (emergency bt 解码, 两次启动一致):
  ak63comp_op_predicate+0x38d → ak641datetime+0x134 → ak63se_predicate+0x1016/
  0x1100/0xff2 → ak63trim_parameter_syn+0x0 → TSP00_ENUM::becomes(4, max 3)
- becomes 实例候选 (nm Li3E): tsp3_msg_type / tsp3_priority (消息系统!) /
  tak_function / tsp00_SqlMode / tak_union_kind / tsp00_SwapKind /
  tsp00_VaReturn / tsp00_VfReturn — **tsp3 系 = 错误消息路径**
  (SQL parse 遇错 → vmessage(priority, msg_type) → becomes(4))
- 深层问题: ADMIN 态下谁在跑 ak63 SQL 编译 (ak63se_predicate/comp_op_predicate/
  641datetime)? 无客户端连接. 嫌疑: restart-record replay 或 kernel-internal
  bootstrap SQL. 断点 ak63se_predicate + follow-fork 未命中 (gdb 冻结子进程)
- QUICK 内核 (VDN_DBG_QUICK=1) 稳定复现违规; 非 QUICK 内核同一 bug = 11s SEGV
  (OOB 写静默破坏内存)
- 测试参数文件现状: /db2/config/TESTDB = bisect B1a 子集 (5 个 cserv 参数 +
  基础修复 + 卷配置); 完整版 = git 历史里的 7372B 版 (含 cserv 全 75 项)
- 下一步: 1) 断点 vmessage/sqlk_assert 抓 param name; 2) 查 ak63se_predicate
  为何在 ADMIN 运行 (k71init 之后的 restart-record replay?); 3) 每个 fix
  自报位置 (QUICK 模式) — 逐个清


## P53h (收尾): 最新状态 — ADMIN 后内部 SQL 执行
- QUICK 模式修复链推进: SqlMode FOR 循环 (枚举影子变量 P53f) →
  b21m mon_rootlist WITH 字段索引 (P53 keep-name 规则扩展到 WITH 字段链)
- 当前违规: "value -1 < bound 0" @ FrameCtrl_IIOManager ctor 附近
  (地址解码噪声), 但 Emergency BT 真实帧 = **a722test_col_qual (SQL 优化器
  qualification 测试) ×3 + a681best_join_strat + a681lowest_multiple_strat**
- **重大发现: 内核在 ADMIN 态 (无客户端) 执行 SQL 优化器!** — 内部 SQL 执行
  (restart-record replay 或 bootstrap), SQL 数据 = 垃圾 → -1 索引
- DISK1.data 全零已验证; LOG1.data 已补建
- strace 确认全部线程死于同一 SIGSEGV (进程级崩溃)
- 下会话: 1) 断点/插桩找 ADMIN 时 SQL 执行的触发者 (grep restart record
  replay: kb71restartrec/k38 读取链); 2) 该路径在无 restart record 时应跳过;
  3) QUICK 模式 + caller=%p 依然是最强武器 (每次违规自报)
- 环境: VDN_DBG_QUICK=1 构建 (batchgen/link_kernel 均支持); 参数文件 =
  B1a 子集 (5645B); 完整 cserv 版在 git 历史


## P53i (收尾): 违规链推进 + 精确调试法确立
- P53f: 枚举 FOR 循环 raw uchar 影子变量 (SqlMode 循环 becomes(4) 修复)
- P53g: WITH 字段链 keep-name 规则扩展 (mon_rootlist [i-1] 修复)
- P53h: 记录字段级基注册表 _PASCAL_FIELD_BASES (Pascal RECORD 内联 ARRAY
  扫描) — ka_startfields 等 0 基字段不再被错误 -1
- **QUICK 内核违规链 (每修一个前进一格, 全部自报位置)**:
  1. value 4 > bound 3 @ TSP00_ENUM::becomes (SqlMode FOR) → 已修
  2. value -1 < bound 0 @ mon_rootlist (WITH 字段) → 已修
  3. value 6 > bound 5 @ mon_rootlist 族 → 已修
  4. value 1024 > bound 1023 @ g01hashprime[...] ← 当前位置
- 4 号上下文: ADMIN 后 A51 缓存分配 (AK51SIZES 打印后), up1=ak260dbproc_call
  +0x5cf, up2=bd30GetTree+0xdb — g01hashprime 是 Pascal [1..1024] 数组,
  谁以 [1024] 访问? 嫌疑: DBPROC 调用路径上的 hashprime 校验和
  (Converter_Page72::CalculateChecksum / Kernel_RestartPage::CalculateChecksum)
  或 ak260dbproc_call 内联的访问. caller=%p 在 -O2 下已失真 (RO 段地址),
  up1/up2 深层返回地址可信
- **重要发现: 内核在 ADMIN 态执行 DBPROC 调用 + 树访问** — 无客户端却有 SQL
  执行 (kernel-internal bootstrap). 这本身是重大架构信息
- 调试循环工具链 (已验证可用):
  1. VDN_DBG_QUICK=1 batchgen+link (descinc/batchgen 已内置开关)
  2. boot_p53.sh → knldiag (cwd 相关: /work/maxdb 或 /tmp/opencode)
  3. gdb_attach3.sh (attach worker, 断点 sqlk_rangeviolation) 抓实时 bt
  4. 违规 → 对照 genimpl 生成码 vs Pascal 源 → 翻译器修 → 重复


## P53j (最终收尾)
- 排除: RestartPage/Converter 校验和循环数学合法 ([0..1023] 内)
- 遗留: 某处 tsp00_Array<int,1024,1024>[1024] 访问 (ADMIN 后 A51 缓存阶段)
- 下会话精确抓法:
  gdb --args 内核 (follow-fork child + detach off) +
  break _ZN11tsp00_ArrayIiLi1024ELi1024EEixEi if $rsi == 1024
  → 停下后 bt 直接定位 (注意 gdb 下时序变慢, 用 600s 超时)
  (本轮 gdb follow-fork 下内核未复现违规 —— 时序依赖, 但 QUICK 检查
   仍会在正常启动时自报 caller=%p)
- 亦可: 在 QUICK 违规消息里加 $rsp 栈转储 hex (80 字) 供离线分析


## P53k (最终): 违规链第 4 层定位完成
- 当前违规: ak260dbproc_call (DBPROC 调用处理, vak260) 内
  tsp00_Array<int,1024,1024>[1024] 访问 — TI 任务 (Task 1) 在 ADMIN 态
- 机制推断: TI 任务处理 restart record (k38 缓冲区, "BACKUP RESTART REC (8K)")
  → 重放中断的 DBPROC 调用 → ak260dbproc_call → 数组 [1024] 越界
- 数据卷全零已验证 — restart record 应为空, 但内核仍走了 DBPROC 处理路径
- 下会话:
  1. 查 vak91/vkb38 中 restart record 的读取与 "存在" 判定条件
     (零记录应跳过 replay; 判定可能读未初始化字段)
  2. gdb follow-fork-child + break ak260dbproc_call (修好转义), 或
     条件断点 _ZN11tsp00_ArrayIiLi1024ELi1024EEixEi if $rsi==1024
     (注意 gdb 命令里的 $rsi 要 \$rsi 转义; 断点符号
      _ZN11tsp00_ArrayIiLi1024ELi1024EEixEi 已验证存在于内核)
  3. 或直接审查 ak260dbproc_call 生成码中所有 [1024] 型访问点
     (vak260.cpp 里 tsp00_Array<...,1024,...> 的 -1 调整状态)
- 调试经验: __builtin_return_address 在 -O2 内联下不可靠 (返回 RO 段垃圾),
  up1/up2 深层返回地址部分可信但受 GOTO_DISP 协程切换污染; QUICK 违规
  消息本身 (value/bound) 是最可靠的信号

### 里程碑总结 (本会话)
- **内核首次到达 ADMIN 态 + 通过版本检查** (之前: 卡 STARTING 永远)
- 修复: 翻译器大括号 bug (P52), 索引基系统缺陷家族 (P53 主+5 子),
  s35func_ptr 半应用, chr 赋值, 枚举 FOR 影子变量, WITH 字段链, 记录字段注册表
- 参数文件完成 (PAGE_SIZE 8192, MAX_REGIONS 256, LOG_MIRRORED, cserv 合并,
  KERNELVERSION 匹配, 卷配置)
- QUICK 范围检查内核 = 持久调试武器 (VDN_DBG_QUICK=1)
