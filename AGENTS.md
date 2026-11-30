# musl libc (OpenHarmony) Agent 指引

> **维护声明（MUST）**：使用 agent 修改代码时，新增源文件、新增/删除公共 API、调整 `libc.map.txt` 符号、新增目录或架构边界，必须同步更新本文件与 `docs/knowledge/` 对应篇目。只记录方案和思路，不记录具体的代码实现行号和符号数量。

## 1. 项目定位

本仓库是 OpenHarmony 系统的 C 标准库实现，基于上游 musl libc 移植并扩展。它不是通用 musl，而是 OpenHarmony 全系统进程依赖的最底层公共库，承担三类职责：
- **标准 libc**：提供 POSIX/C 标准函数（string/stdio/math/thread/network/process…）
- **OH 扩展**：动态链接器（ldso/dlstart/namespace/CFI）、内存安全（fortify/gwp_asan/fdsan）、信号链与钩子（sigchain/hook/syscall_hooks）
- **ABI 边界**：通过 `include/` + `libc.map.txt` 定义全系统公共 C ABI

支持 Linux/LiteOS/UniProton 多内核、19 种 CPU 架构（aarch64/arm/x86_64/riscv64/loongarch64/mips/…）。改动本仓影响**全系统所有进程**，风险极高。

## 2. 代码地图

关键路径（按风险从高到低）：

| 路径 | 职责 | 风险 |
|---|---|---|
| `ldso/linux/` | OH 扩展：namespace、CFI、ADLT、dynlink 修改 | 🔴 OH 特有改量，系统启动关键路径，谨慎修改 |
| `ldso/` | 动态链接器：dlstart 阶段1 + dynlink 标准链接 | 🔴 系统启动关键路径，阶段1 无 libc 可用 |
| `include/` + `libc.map.txt` | 公共头文件 + 符号导出表 | 🔴 ABI 兼容性边界，改错全局受影响 |
| `src/malloc/` | 内存分配器（mallocng、jemalloc、oldmalloc） | 🔴 全局性能/稳定性影响 |
| `src/fortify/` | 缓冲区溢出保护（_chk 函数族） | 🔴 误报/漏报都是安全问题 |
| `src/gwp_asan/` | GWP-ASan 内存安全检测 | 🟡 采样逻辑影响性能 |
| `src/hook/` + `src/sigchain/` + `src/syscall_hooks/` | 信号链/钩子/系统调用拦截 | 🔴 时序敏感，难调试 |
| `arch/` (19架构) | 架构特定实现（asm/syscall） | 🟡 单架构改动不能破坏其他 18 个 |
| `crt/` | C 运行时启动（crt1/scrt1/rcrt1） | 🔴 启动关键路径 |
| `src/fdsan/` | 文件描述符 sanitizer | 🟡 调试路径 |
| `src/string/`、`src/stdio/`、`src/math/` | 标准库函数实现 | 🟢 高频修改，单点影响 |
| `porting/` (6平台) | 平台适配层（旧版本代码） | 🟢 低风险，存量维护 |

高频修改路径：`src/malloc/`、`src/string/`、`src/stdio/`、`include/`、`ldso/linux/`

### 嵌套指南

| 子路径 | 适用范围 |
|---|---|
| `ldso/AGENTS.md` | 动态链接器（dlstart/dynlink/namespace/CFI） |
| `libc-test/AGENTS.md` | libc-test 测试套件结构 |
| `src/string/AGENTS.md` | 字符串函数实现 |
| `src/network/AGENTS.md` | 网络/Socket/DNS 实现 |
| `src/linux/AGENTS.md` | Linux 系统调用 wrapper |
| `src/thread/AGENTS.md` | 线程（pthread/C11 threads）实现 |

### Where to look 速查

常见任务 → 起点源码路径（不是知识文件，是实际改码入口）：

| 任务 | 起点（路径 → 入口文件） |
|---|---|
| 新增/修改公共 API | `include/` → 对应头文件 + `libc.map.txt` |
| 改动态链接器 dlstart | `ldso/dlstart.c` + `ldso/dynlink.c` |
| 改 namespace 隔离 | `ldso/linux/namespace.c` + `ldso/linux/ns_config.c` |
| 改 CFI 校验 | `ldso/linux/cfi.c` + `ldso/linux/cfi.h` |
| 改 malloc 分配器 | `src/malloc/mallocng/` 或 `src/malloc/oldmalloc/` |
| 改 fortify/_chk | `src/fortify/` → 对应 `*_chk.c` |
| 改信号链 | `src/sigchain/linux/sigchain.c` |
| 改用户态 hook | `src/hook/linux/musl_preinit.c` + `malloc_common.c` |
| 改系统调用钩子 | `src/syscall_hooks/linux/syscall_hooks.c` |
| 改架构特定实现 | `arch/<arch>/` → 对应 `bits/` 或 `syscall_arch.h` |
| 改启动代码 | `crt/crt1.c` / `crt/Scrt1.c` / `crt/rcrt1.c` |
| 新增 libc-test 用例 | `libc-test/src/<domain>/` → 对应 `.c` + `.gni` 注册 |

## 3. 知识路由

### 任务路由

做什么任务 → 先读哪篇：

| 任务 | 知识文件 |
|---|---|
| 新增/删除/修改公共 API 或 `libc.map.txt` 符号 | `docs/knowledge/api-compatibility.md` |
| 改动态链接器（dlstart/dynlink/ADLT/合并文件） | `docs/knowledge/dynlink.md` |
| 改 namespace 隔离（dlns/permitted_paths/allowed_libs） | `docs/knowledge/namespace.md` |
| 改 malloc 分配器（mallocng/jemalloc/size class） | `docs/knowledge/malloc.md` |
| 改 fortify/_chk/fdsan/gwp_asan | `docs/knowledge/memory-safety.md` |
| 改信号链（sigchain） | `docs/knowledge/signal-chain.md` |
| 改用户态钩子（hook/RESTRACE）或系统调用钩子（syscall_hooks） | `docs/knowledge/hook.md` |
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
| `src/hook/` | `hook.md` |
| `src/sigchain/` | `signal-chain.md` |
| `src/syscall_hooks/` | `hook.md` |
| `arch/<name>/bits/` | `api-compatibility.md`（架构 bits 属 API 边界） |

### 术语路由

遇到什么术语 → 先读哪篇：

| 术语 | 知识文件 |
|---|---|
| dlstart / dynlink / 动态链接 / 阶段1 / 自举 / ADLT / 合并文件 / prelink / 预链接 / crt1 / scrt1 / rcrt1 / GOT entry / 延迟重定位 / ldso random | `docs/knowledge/dynlink.md` |
| namespace / dlns / dlopen_ns / separated / permitted_paths / allowed_libs / inherit / ns_inherit / Dl_namespace / ns_configor / section.dir.map | `docs/knowledge/namespace.md` |
| malloc / mallocng / oldmalloc / jemalloc / size class / group / meta / meta_area / avail_mask / MMAP_THRESHOLD / MALLOC_FREELIST_HARDENED / MuslFunc / libnative_hook | `docs/knowledge/malloc.md` |
| fortify / _chk / 缓冲区溢出 / GWP-ASan / fdsan / close_tag / FdTable / __fortify_error | `docs/knowledge/memory-safety.md` |
| sigchain / 信号链 / signal_chain_handler | `docs/knowledge/signal-chain.md` |
| RESTRACE / MallocDispatchType / memtrace / syscall_hooks / svc0_entry / HOOK_ENABLE / FDTRACK / hook / dispatch table | `docs/knowledge/hook.md` |
| CFI / 控制流完整性 / cfi_slowpath / cfi_check / icall_item / cfi_modifier / PT_OHOS_CFI_MODIFIER / CFI Shadow / shadow value / LIBRARY_ALIGNMENT / PAC | `docs/knowledge/cfi.md` |
| API / ABI / 兼容性 / 公共头文件 / libc.map.txt / version script / 符号导出 / NDK / MUSL_EXTERNAL_FUNCTION / musl_extended_function / PC专有API | `docs/knowledge/api-compatibility.md` |

### 关键术语（不是 X 而是 Y）

以下术语易被通用理解误导，修改相关代码前须先读对应知识文件：

| 术语 | 不是通用 X，而是 OH 特定 Y | 修改风险 |
|---|---|---|
| **dlstart** | 不是"动态链接开始"通用阶段，而是 OH 阶段1 自举——无 libc/无重定位/无全局变量 | 在此调用 libc 函数即崩溃，先读 `dynlink.md` |
| **namespace** | 不是 Linux mount namespace，而是 OH 动态链接器 SO 隔离容器（dlns_create） | 误改隔离模式导致同名 SO 冲突，先读 `namespace.md` |
| **sigchain** | 不是 POSIX signal handler，而是 OH 强制优先于用户 handler 的信号链 | 应用可绕过 crash 上报/watchdog，先读 `signal-chain.md` |
| **hook (dispatch table)** | 不是调试断点，而是 OH 可插拔的 malloc/socket 等函数 dispatch table | 切换竞态导致性能崩塌或死锁，先读 `hook.md` |
| **MallocDispatchType** | 不是通用 malloc 接口，而是 OH 的函数指针 dispatch table（NULL 时零开销直通） | 原子性错误导致非 hook 进程受影响，先读 `hook.md` |
| **CFI Shadow** | 不是通用控制流保护，而是 LLVM Cross-DSO 的地址→`__cfi_check` 映射稀疏数组 | shadow 散列冲突导致合法调用被拒，先读 `cfi.md` |
| **libc.map.txt** | 不是普通链接脚本，而是 libc.so 符号导出的唯一 ABI 契约源头 | 删符号即破坏 ABI，全系统崩溃，先读 `api-compatibility.md` |
| **MUSL_EXTERNAL_FUNCTION** | 不是标准编译宏，而是 OH 控制的 PC 专有 API 可见性开关 | 误在移动端开启导致非预期 API 暴露，先读 `api-compatibility.md` |

## 4. 约束边界

### 约束

- **ABI 稳定边界**：`include/` 中已发布的函数签名、返回值语义、errno 行为不得修改；`libc.map.txt` 已有符号不得删除
- **CFI 编译器耦合**：icall_item 结构与编译器校验表格式绑定，修改需同步编译器侧
- **信号链顺序**：handler 执行顺序是约定好的，不可随意调换
- **不引入新依赖**：除非任务明确要求

### 新增接口实现（Implementing new interfaces）

- **遵循 musl 代码风格**：新增接口以 musl 上游风格为准——tab 缩进、K&R 风格大括号、每行尽量控制在 80 列以内；优先复用 `src/internal/` 下的现有抽象（如 `syscall.h`、`atomic.h`、`libc.h`），不引入 C++、多余封装或非必要的动态分配。错误返回遵循该接口自身的约定（如 POSIX 的 `errno`+`-1`/`NULL`、`pthread_*` 直接返回错误码且不设 `errno`，以及部分扩展接口返回 `-1` 但不设 `errno` 等），以标准文本、上游行为或本仓库接口文档为准，不要自行统一或混用不同风格。同步对齐本仓库 `docs/interface/` 的接口文档。
- **规避第三方版权风险**：新增接口应参照 POSIX/C 标准文本和公开行为描述独立实现，算法、数据结构及变量命名均自行设计。一般情况下禁止引入第三方代码；确需引入第三方代码时，须确认许可证与本仓库（MIT/BSD 等）兼容，保留必要版权声明并同步更新 `COPYRIGHT` 和 `README.OpenSource`；许可证不明确时先确认，不得默认可用。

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
- 修改 `docs/status.md` 中"导出接口无公共头文件"相关条目（涉及 ABI 约定）

### 架构不变量

以下为硬性架构规则，违反即架构破坏（引用时说"违反不变量 #N"）：

1. **ABI 单一源头**：`libc.map.txt` 是 libc.so 符号导出的唯一源头，不可用其他方式控制导出
2. **dlstart 阶段1 无 libc**：`ldso/dlstart.c` 阶段1 无重定位/无 libc，不得调用任何 libc 函数或使用全局变量
3. **CFI Shadow 256KB 对齐**：DSO 加载地址必须 256KB 对齐，否则 shadow 散列不唯一
4. **Shadow mremap 原子切换**：CFI shadow 更新必须用 `mremap(MREMAP_FIXED)` 原子替换，不可直接写入
5. **syscall_hooks 先于子线程**：`set_syscall_hooks()` 必须在所有子线程创建前安装，否则返回 -EPERM
6. **跨架构不污染**：单架构 `arch/<name>/` 改动不得引入其他 18 个架构未实现的语义差异

### 反模式（❌ 常见陷阱）

- ❌ 为通过测试删除 fortify/gwp_asan/fdsan 检查（应：保留检查，修复检测到的真实 bug）
- ❌ 在 dlstart 阶段1 调用 malloc/printf 等 libc 函数（应：只用直接 syscall，无 libc 依赖）
- ❌ 手工编辑 `libc.map.txt` 删符号"清理无用导出"（应：符号删除需全系统 ABI 影响评估）
- ❌ 单架构只测自己的 asm 就上库（应：19 个架构全验证 or 说明覆盖范围）
- ❌ 用 `./configure && make` 在子目录构建验证（应：从 OH 源码根 `./build.sh`）
- ❌ 修改 malloc 分配器不跑稳定性测试就声称完成（应：长时间压力测试验证无泄漏/死锁/崩溃）

### 编辑前声明

动手编辑代码前，须在回复中明确以下四项：

1. **任务类别**：公共 API / 内部实现 / 链接器 / 内存安全 / 信号钩子 / 架构 / 构建 / 测试 / 其他
2. **已读文档**：按 §3 知识路由加载了哪些 `docs/knowledge/` 文件
3. **适用约束**：§4 的 Do not / Ask before / 架构不变量中哪些适用于本任务（引用编号）
4. **验证计划**：将跑哪些 §5 验证命令

## 5. 验证闭环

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

### 按变更类型验证

不同变更风险不同，最小验证集也不同：

| 变更类型 | 最小验证 |
|---|---|
| 修改内部实现（非 API/ABI） | musl_all 编译 + 相关 libc-test 子项 |
| 新增/删除/修改公共 API 或 `libc.map.txt` 符号 | musl_all + libctest + NDK 头文件/符号暴露检查 + 相关 XTS 兼容性测试（以 test/xts 实际套件为准）+ 兼容性评估 |
| 修改动态链接器（ldso/dlstart/dynlink） | musl_all + libctest + 稳定性测试（启动/加载压力） |
| 修改 malloc 分配器 | musl_all + libctest + 稳定性测试（内存泄漏/死锁）+ Benchmark |
| 修改 fortify/gwp_asan/fdsan | musl_all + libctest + 安全场景测试 |
| 修改信号链/hook/syscall_hooks | musl_all + libctest + 稳定性测试（时序/竞态） |
| 修改架构特定实现（`arch/<name>/`） | musl_all + 该架构 libctest + 跨架构一致性检查 |
| 修改 namespace 配置/解析 | musl_all + namespace 隔离场景测试 |
| 修改 CFI（icall_item/shadow/PAC） | musl_all + libctest + CFI 校验场景测试 |
| 仅测试变更 | 运行变更的 libc-test 子项 + 相邻相关测试 |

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

## 6. 历史记录

| version | date | modify content | writer |
|---|---|---|---|
| v0.1 | 2026-11-28 | 按规则集 v1.0 整改 AGENTS.md：补齐五段骨架/三表路由/Do not/Done/反伪造/最终回复/编辑前声明/反模式/架构不变量/风险分级/嵌套清单/Changelog/Frontmatter/Skill 表；knowledge 文档删除写死数值；signal-hook.md 拆分为 signal-chain.md + hook.md | human + agent |

## 7. Frontmatter

```yaml
---
repo_path: third_party/musl
subsystem: musl
component: musl
primary_language: C
last_updated: 2026-11-28
---
```

## 8. 技能调用

| 场景 | 调用技能 |
|---|---|
| C 代码风格检查 | `ohos-dev-cpp-coding-style` |
| 构建诊断 | `ohos-dev-build-execution-diagnosis` |
| 单测生成 | `ohos-test-ut-generation` |
| 设备调试（推送/运行 libc-test） | `ohos-dev-hdc-command-usage` |
| PR 审查 | `ohos-dev-gitcode-pr-review` |
| CI 分析 | `ohos-ci-openharmony-ci-analysis` |
| 安全审查（fortify/gwp_asan/cfi） | `ohos-dev-security-code-review` |
| 无匹配项 | 显式声明"无" |
