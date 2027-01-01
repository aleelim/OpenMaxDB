# OpenMaxDB 复活项目 · 当前状态报告

## 内核状态: 运行中 (T1 调度器活跃, 54 任务创建, 20 US 任务等待连接)

```
SERVERDB: TESTDB
T1     Timer        Running
T21    Utility      Inactive
20 Tasks 'Connect wait'
UKT1(TI)  UKT2(AL,TW,2*DW,1*GC,2*EV,2*BUP,10*SV,20*US)  UKT3(UT)
Threads: COORDINATOR / CONSOLE / TIMER / REQUESTOR / DEV0
```

## 二进制部署 (/db2/pgm/)
| 文件 | 大小 | 状态 |
|---|---|---|
| kernel | 14.4MB | 稳态运行 |
| cons | 920KB | 诊断通道正常 |
| dbmcli | 2.2MB | 入口活, 管道协议 |
| dbmsrv | 1.5MB | 骨架活 |

## 已完成里程碑
1. M0: 编译基础 (P1-P42, VDN 338/413, SAP C++ 173/173)
2. M1: 内核链接 (12005 函数, undefined=0)
3. M2: 内核稳态运行 (gdb 验证 + cons 诊断)
4. P45-P51: 系统性修复 (RTEConf/parser/compiler/protocol)

## 下一步路线 (按优先级)
1. utility 会话协议实现 (comseg 通讯, 参照 PROTOCOL_NOTES.md)
2. db_activate → 数据卷初始化
3. SQL 会话 (dbmcli -uSQL sql_execute)
4. 数据持久化验证

## 关键修复
- P45: RTEConf 空字符串解析器越界读
- P46: compile_tu 共享列表泄漏
- P48: sqlx 族真实现
- P50: AF_UNIX socketpair 传输
- P51: ctrlservcommand 协议闭环
