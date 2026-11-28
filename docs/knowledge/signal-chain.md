# 信号链知识

本文记录信号链（sigchain）的框架设计、专有名词和修改约束。
sigchain 是 OH 在标准 musl 之上新增的信号处理器链机制，上游 musl 无。

## 设计目的

确保 OH 系统信号处理器（crash 上报、内存泄漏检测、watchdog）在应用注册的 handler 之前执行，且应用无法绕过。

## 框架设计

### 信号处理器链

- 通过 `add_special_signal_handler()` 注册 OH 特殊 handler，存储在 `sc_signal_chain` 数组（每信号最多 4 个）
- 内核级 handler 是单一的 `signal_chain_handler` 多路复用器：先执行特殊 handler，再执行用户 handler
- `intercept_pthread_sigmask()` 阻止应用屏蔽 sigchain 管理的信号
- `sigaction(SIG_DFL)` 不会移除链：通过 `SYS_rt_tgsigqueueinfo` 重新发起

## 专有名词

| 名词 | 定义 |
|---|---|
| **sigchain** | 信号处理器链，OH 特殊 handler + 用户 handler 的优先级多路复用 |
| **special signal handler** | OH 系统级信号处理器（crash/leak/watchdog），优先于用户 handler 执行 |
| **signal_chain_handler** | 内核级单一多路复用器，遍历执行特殊 handler + 用户 handler |

## 关键机制

| 机制 | 位置 | 说明 |
|---|---|---|
| 信号链核心 | `src/sigchain/linux/sigchain.c` | 处理器注册/多路复用/拦截 sigmask |

## 约束

- **信号 35（freeze/DFX）和 38（watchdog/debug）不可被阻塞或移除**
- **sigchain 必须在 sigaction(SIG_DFL) 后仍存活**，通过重新发起机制保证
- **pthread_sigmask 在 handler 内部被拦截**，防止死锁
