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
