# musl libc (OpenHarmony) Agent 指引

> **维护声明（MUST）**：使用 agent 修改代码时，新增源文件、新增/删除公共 API、调整 `libc.map.txt` 符号、新增目录或架构边界，必须同步更新本文件与 `docs/knowledge/` 对应篇目。行数/符号数等易变数值不要写死在文档中。

## 1. 代码地图

本 AGENTS.md 适用于仓库根目录。本仓库实现 OpenHarmony 的 C 标准库（基于 musl），核心职责是提供高效、标准兼容的 libc 实现，支持 Linux/LiteOS/UniProton 多内核、多架构。

关键路径（按风险从高到低）：

| 路径 | 职责 | 风险 |
|---|---|---|
| `ldso/linux/` | OH 扩展：namespace、CFI、ADLT、dynlink 修改 | OH 特有改量，系统启动关键路径，谨慎修改 |
| `ldso/` | 动态链接器：dlstart 阶段1 + dynlink 标准链接 | 系统启动关键路径，阶段1 无 libc 可用 |
| `include/` + `libc.map.txt` | 公共头文件 + 符号导出表 | ABI 兼容性边界，改错全局受影响 |
| `src/malloc/` | 内存分配器（mallocng、jemalloc） | 全局性能/稳定性影响 |
| `src/fortify/` | 缓冲区溢出保护（_chk 函数族） | 误报/漏报都是安全问题 |
| `src/gwp_asan/` | GWP-ASan 内存安全检测 | 采样逻辑影响性能 |
| `src/hook/` + `src/sigchain/` + `src/syscall_hooks/` | 信号链/钩子/系统调用拦截 | 时序敏感，难调试 |
| `arch/` (19架构) | 架构特定实现（asm/syscall） | 单架构改动不能破坏其他 18 个 |
| `crt/` | C 运行时启动（crt1/scrt1/rcrt1） | 启动关键路径 |
| `src/fdsan/` | 文件描述符 sanitizer | 调试路径 |
| `porting/` (6平台) | 平台适配层（旧版本代码） | 低风险，存量维护 |

高频修改路径：`src/malloc/`、`src/string/`、`src/stdio/`、`include/`、`ldso/linux/`

## 2. 知识路由

### 任务路由

做什么任务 → 先读哪篇：

| 任务 | 知识文件 |
|---|---|
| 新增/删除/修改公共 API 或 `libc.map.txt` 符号 | `docs/knowledge/api-compatibility.md` |
| 改动态链接器（dlstart/dynlink/ADLT/合并文件） | `docs/knowledge/dynlink.md` |
| 改 namespace 隔离（dlns/permitted_paths/allowed_libs） | `docs/knowledge/namespace.md` |
| 改 malloc 分配器（mallocng/jemalloc/size class） | `docs/knowledge/malloc.md` |
| 改 fortify/_chk/fdsan/gwp_asan | `docs/knowledge/memory-safety.md` |
| 改信号链/hook/syscall_hooks | `docs/knowledge/signal-hook.md` |
| 改 CFI（icall_item/shadow/PAC） | `docs/knowledge/cfi.md` |

### 路径路由

改哪个路径 → 先读哪篇：

| 路径 | 知识文件 |
|---|---|
| `include/` + `libc.map.txt` | `api-compatibility.md` |
| `ldso/`（dlstart/dynlink 标准） | `dynlink.md` |
| `ldso/linux/`（OH 扩展：namespace/CFI/ADLT） | `dynlink.md` + `namespace.md` + `cfi.md` |
| `crt/`（crt1/scrt1/rcrt1） | `dynlink.md` |
| `src/malloc/` | `malloc.md` |
| `src/fortify/` | `memory-safety.md` |
| `src/gwp_asan/` | `memory-safety.md` |
| `src/fdsan/` | `memory-safety.md` |
| `src/hook/` | `signal-hook.md` |
| `src/sigchain/` | `signal-hook.md` |
| `src/syscall_hooks/` | `signal-hook.md` |
| `arch/<name>/bits/` | `api-compatibility.md`（架构 bits 属 API 边界） |

### 术语路由

遇到什么术语 → 先读哪篇：

| 术语 | 知识文件 |
|---|---|
| dlstart / dynlink / 动态链接 / 阶段1 / 自举 / ADLT / 合并文件 / prelink / 预链接 / crt1 / scrt1 / rcrt1 / GOT entry / 延迟重定位 / ldso random | `docs/knowledge/dynlink.md` |
| namespace / dlns / dlopen_ns / separated / permitted_paths / allowed_libs / inherit / ns_inherit / Dl_namespace / ns_configor / section.dir.map | `docs/knowledge/namespace.md` |
| malloc / mallocng / oldmalloc / jemalloc / size class / group / meta / meta_area / avail_mask / MMAP_THRESHOLD / MALLOC_FREELIST_HARDENED / MuslFunc / libnative_hook | `docs/knowledge/malloc.md` |
| fortify / _chk / 缓冲区溢出 / GWP-ASan / fdsan / close_tag / FdTable / __fortify_error | `docs/knowledge/memory-safety.md` |
| sigchain / 信号链 / signal_chain_handler / RESTRACE / MallocDispatchType / memtrace / syscall_hooks / svc0_entry / HOOK_ENABLE / FDTRACK | `docs/knowledge/signal-hook.md` |
| CFI / 控制流完整性 / cfi_slowpath / cfi_check / icall_item / cfi_modifier / PT_OHOS_CFI_MODIFIER / CFI Shadow / shadow value / LIBRARY_ALIGNMENT / PAC | `docs/knowledge/cfi.md` |
| API / ABI / 兼容性 / 公共头文件 / libc.map.txt / version script / 符号导出 / NDK / MUSL_EXTERNAL_FUNCTION / musl_extended_function / PC专有API | `docs/knowledge/api-compatibility.md` |

## 3. 约束边界

### 约束

- **ABI 稳定边界**：`include/` 中已发布的函数签名、返回值语义、errno 行为不得修改；`libc.map.txt` 已有符号不得删除
- **CFI 编译器耦合**：icall_item 结构与编译器校验表格式绑定，修改需同步编译器侧
- **信号链顺序**：handler 执行顺序是约定好的，不可随意调换
- **不引入新依赖**：除非任务明确要求

### Do not

以下为硬性禁止，违反即破坏 ABI 或系统稳定性：

- **不得删除 `libc.map.txt` 已有导出符号**：删符号即破坏 ABI，导致依赖进程崩溃
- **不得手工编辑 `libc.map.txt` 的自动生成段**：以 `src/` 实际导出和构建产物为准
- **不得绕过 NDK 头文件/符号暴露检查**：公共 API 变更必须通过 NDK 合规校验
- **不得在 `dlstart` 阶段1 调用任何 libc 函数或使用全局变量**：此时无重定位、无 libc 可用
- **不得为通过测试而删除日志/错误码/sanitizer 检查**
- **不得单架构改动引入其他 18 个架构未实现的语义差异**

### 先问（Ask before）

- 修改 `include/` 中任何公共头文件
- 修改 `libc.map.txt`
- 修改 `ldso/` 下动态链接器代码
- 修改 `dlstart.c` 或 `crt/` 下的启动代码
- 修改 namespace 配置格式或 `ld-musl-namespace-*.ini` 解析逻辑
- 新增或修改 malloc 分配器核心逻辑（非 bug fix）
- 修改 CFI icall_item 结构定义

## 4. 验证闭环

### 编译验证

```sh
# 全量构建（从 OpenHarmony 源码根执行）
./build.sh --product-name rk3568 --build-target musl_all

# 构建并运行测试
./build.sh --product-name rk3568 --build-target libctest
```

### 单点功能验证

编译产物为可执行二进制，直接推送至设备运行：

1. 在 `libc-test/src/` 对应目录下编写测试用例
2. 在对应 `.gni` 文件中注册测试目标
3. 构建单个测试目标，生成可执行二进制
4. 推送至设备直接执行 `./<test_name>`

### 代码上库验证要求

| 验证项 | 说明 | 触发条件 |
|---|---|---|
| 需求/问题场景测试 | 根据变更场景编写或运行针对性测试 | 必选 |
| libc-test | `./build.sh --product-name rk3568 --build-target libctest` | 必选 |
| XTS actsToolchainTest | OpenHarmony XTS 工具链兼容性测试套件 | 必选 |
| XTS actsThirdPartyMuslTest | OpenHarmony XTS 三方 musl 兼容性测试套件 | 必选 |
| 稳定性测试 | 长时间压力测试，验证无内存泄漏/死锁/崩溃 | 必选 |
| NDK 头文件/符号暴露检查 | C 库公共头文件和符号导出合规性检查 | 必选 |
| Benchmark | 性能基准测试，对比变更前后性能数据 | 根据场景 |

### Done 定义

一个任务视为完成，须同时满足：

- 变更行为已实现，且覆盖错误路径（新增错误路径有返回码与日志）
- 部件构建 `./build.sh --product-name rk3568 --build-target musl_all` 已跑通，或说明无法运行的原因
- 相关 `libc-test` 子项已跑通（`--build-target libctest`），或说明无法运行的原因
- `git diff` 仅含预期改动，无无关文件/调试残留
- 公共 API/ABI 变更已标注兼容性影响（新增符号/改签名/删符号）
- 新增源文件/目录已在 `AGENTS.md` 或对应嵌套指南登记

### 禁止伪造验证

- **不得将未执行的验证描述为已通过**
- **构建环境不可用时不准声称完成**：列出应执行命令、预期结果、未验证项与原因
- **不得用"理论上正确""应当通过"等表述替代实测**
- 未验证项必须显式列出，不得省略

### 最终回复格式

完成任务后的回复须包含以下五字段：

- **变更摘要**：改了什么、为什么改、涉及哪些文件/路径
- **验证结果**：跑了哪些验证（musl_all/libctest/单点测试/NDK 检查…），每项的实际结果（通过/失败/未运行）
- **兼容性影响**：是否影响公共 API/ABI、是否影响 `libc.map.txt` 符号、跨架构影响、其他进程依赖
- **未验证项**：哪些验证未跑及原因（环境不可用/无设备/超出范围）
- **遗留项**：后续需跟进的事项、已知风险、待补测试
