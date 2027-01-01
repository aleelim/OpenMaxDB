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


## 连接包格式 (gen003.h:164, RTE_CONPKT_SIZE = 24 + sizeof(rte_connect_packet))

写 FIFO-CONSOLE 的包 = [rte_header 24B] + [rte_connect_packet]

### rte_connect_packet (紧跟 rte_header 之后):
```
tsp00_C2      cp_mess_code           // 字符码/交换
tsp00_Int2    cp_connect_length      // 本包长度 (不含 rte_header)
tsp00_Uint1   cp_service_type        // 服务类型
tsp00_Uint1   cp_os_type             // 操作系统类型
tsp00_Uint1   cp_filler1             // 对齐
tsp00_Uint1   cp_filler2             // 对齐
tsp00_Int4    cp_max_segment_size    // 最大段大小
tsp00_Int4    cp_max_data_size       // 最大数据大小 (含 min reply)
tsp00_Int4    cp_packet_size         // 包大小 (来自 XParam)
tsp00_Int4    cp_min_reply_size      // 最小回复大小
tsp00_C8      cp_server_db           // 8 字节
tsp00_C8      cp_client_db           // 8 字节
tsp00_C256    cp_var_part            // 选项区 (sql42_put_* 写入)
```

### RTE_CONPKT_MINSIZ = RTE_CONPKT_SIZE - sizeof(tsp00_C256)
### = 24 + sizeof(rte_connect_packet) - 256

### REQUESTOR 处理流程 (ven84.c:168 e84_RecvConpkt):
1. 先读 RTE_CONPKT_MINSIZ (最小包)
2. 确定实际长度 (从 cp_connect_length)
3. 读完剩余部分 (cp_var_part)
4. 调用 e84_request(header) 处理

### REQUESTOR e84_request (ven84.c:238):
1. sql42_extract_conpkt → 解析 rte_header 字段
2. sql42_get_int4(header, OPT_PKTCNT, &pktcnt)
3. sql42_get_int4(header, OPT_PID, &lpid)
4. sql42_get_int4(header, OPT_SEMID, &semid)
5. sql42_get_int4(header, OPT_SHMID, &shmid)
6. sql42_get_string(header, OPT_FIFO, file) → 打开回复 FIFO
7. 检查 KGS->state (SERVER_COLD/STANDBY/WARM 才接受)
8. e84_find_free_task → 找空闲 US 任务
9. e84_accept → 接受连接

### 内核状态值 (geo00_2.h):
SERVER_UNKOWN=0, OFFLINE=20, STARTING=21, ADMIN=22, STANDBY=23, ONLINE=24
SERVER_COLD = SERVER_ADMIN = 22
SERVER_WARM = SERVER_ONLINE = 24


## sql42_put_int4 选项精确格式 (从内核反汇编破解)

### 格式: [tag(1)][pad(1)][int4_value(4)] = 6 bytes
```
cp_var_part[cp_connect_length]     = tag_byte      (1 byte)
cp_var_part[cp_connect_length+1]   = padding       (1 byte)  
*(int*)&cp_var_part[cp_connect_length+2] = value   (4 bytes)
```
cp_connect_length += 6
rh_act_send_len += 6
rh_max_send_len += 6

### sql42_get_int4 解析 (从反汇编):
```
rax = header + 0x18 (= rte_connect_packet)
读 cp_connect_length (2 bytes at rconnect[2])
扫描 cp_var_part (从 rconnect[0x28] 开始) 找 tag byte
找到后读 [tag+2] 处的 4 字节 = value
```

### FIFO-CONSOLE 连接包总大小:
rte_header(24) + rte_connect_packet(固定 40 + var_part(N)) = 64 + N

### Python 发送代码 (修正版):
```python
# rte_connect_packet:
cp = bytearray(296)
cp[0:2] = b'AS'                          # mess_code
struct.pack_into('<h', cp, 2, voff)      # cp_connect_length (= 选项区已用字节数)
cp[4] = 1                                # service_type
cp[5] = 3                                # os_type (UNIX)
struct.pack_into('<i', cp, 8, 0x80000)   # max_segment
struct.pack_into('<i', cp, 12, 0x80000)  # max_data
struct.pack_into('<i', cp, 16, 65536)    # packet_size
struct.pack_into('<i', cp, 20, 4096)     # min_reply
cp[24:32] = b'        '                  # server_db
cp[32:40] = dbname.ljust(8)[:8].encode() # client_db
# var_part 选项 (每个 int4 = 6 bytes: [tag][0x00][int4_le]):
vp = bytearray(256)
voff = 0
vp[voff] = 0x43; struct.pack_into('<i',vp,voff+2,1); voff += 6      # PKTCNT
vp[voff] = 0x44; struct.pack_into('<i',vp,voff+2,os.getpid()); voff += 6  # PID
vp[voff] = 0x53; struct.pack_into('<i',vp,voff+2,semid); voff += 6   # SEMID
# OPT_FIFO: tag + string + NUL
vp[voff] = 0x46
fifo_b = reply_fifo.encode() + b'\x00'
struct.pack_into('<i',vp,voff+1,len(fifo_b))
vp[voff+5:voff+5+len(fifo_b)] = fifo_b
voff += 5 + len(fifo_b)
# 写入 packet: offset = 24 (rte_hdr) + 40 (conn_pkt fixed)
packet[64:64+256] = vp
struct.pack_into('<i',packet,2,voff)  # cp_connect_length
```

### 已知问题: 内核 KGS state = 22 (ADMIN) 确认正确, REQUESTOR 收到了 320B 包但未回复.
### 可能原因: var_part 选项格式仍有细微不匹配 (pad 位置/字节序), 需 gdb 追踪内核 e84_request 的 sql42_get_int4 返回值.


## 当前阻塞点 (迭代 97/98)

### 现象: FIFO-CONSOLE 写入 320 字节成功, 内核 REQUESTOR 收到但未回复
### 已排除: FIFO 阻塞问题 (O_RDWR + full 320 bytes 发送成功)
### 需要调试: gdb attach 内核 → break sql42_get_int4 → 观察选项解析

### sql42_put_int4 修正格式 (从反汇编):
每 int4 选项 6 bytes: [tag(1)][int4_value(4)][pad(1)]
- tag at var_part[cp_connect_length + 0]
- value at var_part[cp_connect_length + 1] (4 bytes)
- var_part[cp_connect_length + 5] = pad
- cp_connect_length += 6

### 完整包大小: RTE_CONPKT_SIZE = 320 (24 rte_hdr + 40 conn_pkt_fixed + 256 var_part)
### var_part 选项必须填满 256 bytes (剩余填零)

### 发送测试代码: /tmp/opencode/shims/omx_connect_v2.c
### 发送方式: /tmp/opencode/test_chain.sh (kernel 后台 + connect test)
