# OpenMaxDB: 内核 Utility 会话协议文档 (M2d 实现参照)

## 来源
- 客户端: `en/ven33.c` (sql33_connect/request/receive/release)
- 内核: `en/ven75.c` (sql32_attach_comseg, 任务 accept)
- 结构: `en/gen003.h` (comseg_header, rte_header, connection_info)
- KGS: `en/gen50.h` (KERNEL_GLOBAL_SECTION, ten50_UKT_Control)

## 通讯模型
```
Client (dbmsrv/util)                    Kernel (US task)
    |                                       |
    |=== create shm (comseg) ==============>|
    |=== write IPC file ==================>|  (kernel scans dir)
    |=== semop (signal kernel) ===========>|
    |                                       |=== ven75 accept (attach comseg)
    |                                       |=== task state: CONNECTWAIT → RUNNING
    |<== semop (kernel signals ready) ======|
    |                                       |
    |=== write cmd to packet ==============>|
    |=== semop (request) =================>|
    |                                       |=== process command
    |<== semop (reply ready) ==============|
    |<== read reply from packet ===========|
```

## comseg_header (gen003.h:242)
```
ten_com_long  cs_size            // shm 总大小
int           cs_version         // 版本
int           cs_packet_cnt      // 包数量
ten_com_long  cs_packet_size     // 每包大小
ten_com_long  cs_list_offset     // 包偏移列表起始
int           cs_current_packet  // 当前包索引
pid_t         cs_client_pid      // 客户端 PID
pid_t         cs_server_pid      // 服务端 PID
tsp00_Int4    cs_client_ref      // 客户端引用号
tsp00_Int4    cs_server_ref      // 服务端引用号
int           cs_client_state    // 客户端通讯状态
int           cs_server_state    // 服务端通讯状态
int           cs_client_flag     // 客户端包可用标志
int           cs_server_flag     // 服务端包可用标志
```

## rte_header (gen003.h:132) — 每个包的头
```
tsp00_Int4  rh_act_send_len       // 本段长度 (含 rte_header)
tsp00_Uint1 rh_protocol_id        // 协议 ID
tsp00_Uint1 rh_mess_class          // 消息类
tsp00_Uint1 rh_rte_flags           // 修饰符
tsp00_Uint1 rh_residual_packets    // 后续段数
tsp00_Int4  rh_sender_ref          // 发送者引用号
tsp00_Int4  rh_receiver_ref        // 接收者引用号
tsp00_Int2  rh_rte_return_code     // 错误码
tsp00_Uint1 rh_new_swap_type       // 字节序
tsp00_Uint1 rh_filler1
tsp00_Int4  rh_max_send_len        // 总包长
```

## connection_info (gen003.h:368) — 连接信息
```
time_t    ci_connect_time       // 连接时间
int       ci_state              // 连接状态
int       ci_service            // 服务类型 (KNL: UT/US)
int       ci_protocol           // 连接方法 (SHM/BIGSHM)
int       ci_packet_cnt         // 包数
long      ci_packet_size        // 包大小
long      ci_min_reply_size     // 最小回复大小
long      ci_max_data_size      // 最大数据大小
pid_t     ci_my_pid             // 自身 PID
pid_t     ci_peer_pid           // 对端 PID
tsp00_Int4 ci_my_ref            // 自身引用号
tsp00_Int4 ci_peer_ref          // 对端引用号
int       ci_my_semid           // 自身信号量 ID
int       ci_peer_semid         // 对端信号量 ID
int       ci_shmid              // comseg 的 SHM ID
void*     ci_big_comseg         // big comseg 地址
void*     ci_comseg             // comseg_header 地址
void*     ci_compack            // rte_header 地址
```

## 实现步骤 (M2d 完成)
1. 创建 comseg shared memory (shmget IPC_PRIVATE)
2. 初始化 comseg_header
3. 写 IPC 文件到 /db2/ipc/db:<name>/ (内核扫描此目录)
4. 信号内核 (semop 或 FIFO)
5. 等待内核 accept (cs_server_state 变化)
6. 写 utility 命令到 rte_header+packet
7. 设置 cs_client_flag (包可用)
8. 等待 cs_server_flag (内核回复)
9. 读回复

## 内核 IPC 目录
路径: /db2/ipc/db:<dbname>/
文件:
- FIFO-CONSOLE       控制台管道 (cons/诊断用)
- -m<shmid>          共享内存段 ID
- -s<semid>          信号量 ID
- TESTDB             数据库信息 (长度前缀格式)
