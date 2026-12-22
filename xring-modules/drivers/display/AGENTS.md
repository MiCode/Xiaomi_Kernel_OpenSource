# `drivers/display/` – 智能体指南（Agent Guide）

本目录包含 XRing 显示相关的 **Linux 内核驱动**（DLKM），以 **DPU DRM/KMS** 显示管线（DSI/DP）为核心，并包含若干相关辅助模块。

> 作用域说明
> - 仅内核侧：DRM/KMS 对象、atomic state、硬件编程、时钟/电源、IRQ/vblank、DMA-BUF/同步栅栏、debugfs 等。
> - 用户态策略（HWC/SurfaceFlinger 的“strategy”“layer split”等决策）原则上 **不应放在这里**；内核侧只需要实现并遵守 KMS ABI（properties/blobs），正确消费用户态通过 property 下发的状态。

## 1) 目录结构（taxonomy）
本目录顶层 `README` 描述了推荐的目录划分与命名规则。新增代码请放到对应子目录，并遵循既有命名风格。

常见子树：

- `dpu/`
  - DPU DRM/KMS 主驱动（`CONFIG_DRM_XRING=m/y` 时模块名通常为 **`xring-drm`**）。
  - 提供 KMS 对象（CRTC/plane/connector/encoder）与 atomic properties。
  - 包含核心能力：format/modifier、GEM、cmdlist、资源管理、电源/idle、异常等。

- `dpu/dsi/` 与 `dpu/dsi/drm/`
  - DSI 框架、panel 解析，以及 DSI 的 DRM glue（如 `dsi_connector`、`dsi_encoder` 等）。

- `dpu/dp/` 与 `dpu/hw/dp/`
  - DisplayPort 框架与对应 hw ops。

- `dpu/hw/`
  - DPU 各硬件模块的抽象层。
  - `hw_ops/`：各 block 的底层 ops（`dpu_hw_*_ops.[ch]`）。
  - `hw_ops/hw_reg/`：自动生成的寄存器头文件。

- `ade/`
  - 通过顶层 `Kbuild`/`Kconfig` 集成的其他显示相关模块。

## 2) 构建集成（在哪里加文件）
- 顶层：
  - `drivers/display/Kbuild` 会包含 `dpu/`、`ade/`。
  - `drivers/display/Kconfig` 会 source 各子目录的 Kconfig。

- DPU 驱动开关：
  - `dpu/Kconfig` 定义 `CONFIG_DRM_XRING`（tristate）以及平台开关（如 `CONFIG_XRING_DRM_O3`）。

- DPU 编译单元：
  - `dpu/Kbuild` 负责构建 `xring-drm.o`（由大量 `.o` 组成），并设置 include path / 编译宏。
  - 平台相关的 include/对象通过 `XRING_PLATFORM_VERSION`（如 `o3`）与 `CONFIG_XRING_DRM_O*` 选择。

**约定（Conventions）**
- 命名：
  - DPU 核心：`dpu_xxx.c/.h`
  - HW ops：`dpu_hw_xxx_ops.c/.h`
  - 寄存器头：`dpu_hw_xxx_reg.h`
- 新增编译单元优先加入对应子目录的 `Kbuild`，保持就近维护。

## 3) DRM/KMS atomic 工作流契约（必须遵守）
本驱动遵循标准 **atomic** 提交流程。必须保持职责边界清晰：

### 3.1 `atomic_check` 必须无副作用
- 只做约束校验：format/modifier（如 AFBC）、scale/crop、zpos/blend、带宽/时钟可行性、路由/绑定限制等。
- **禁止** 在 `atomic_check` 写寄存器、开关时钟、上下电（power domain）。

### 3.2 提交流程（commit tail）
驱动在 `dpu_drv.c` 中的 `dpu_drm_atomic_commit_tail()` 采用如下顺序：

1. `kms->prepare()`
2. `drm_atomic_helper_commit_modeset_disables()`
3. `drm_atomic_helper_commit_modeset_enables()`
4. `kms->pre_commit()`
5. `drm_atomic_helper_commit_planes(..., DRM_PLANE_COMMIT_ACTIVE_ONLY)`
6. `kms->post_commit()`
7. `drm_atomic_helper_commit_hw_done()`
8. `drm_atomic_helper_cleanup_planes()`
9. `kms->wait_for_hw_cfg_done()`
10. `kms->finish()`

新增特性时，需要明确它属于哪一阶段（prepare/pre_commit/plane commit/post_commit/finish 等），并确保顺序正确。

### 3.3 Fence / 阻塞行为
- 提交路径不得无限期阻塞。
- 如需等待，必须使用有界超时，并返回可诊断的错误码。
- IRQ/vblank 热路径禁止刷屏式日志；使用 tracepoint 或限频日志。

## 4) KMS ABI：properties、enum 与 blob
用户态通过 DRM properties（CRTC/plane/connector 等对象上的 property）下发配置。

### 4.1 Property 命名
- 与本仓库既有命名/风格保持一致。
- 优先使用“功能语义命名”，避免直接用寄存器字段命名。
- 现有 property 视为 ABI：避免重命名/删除/改变语义。

### 4.2 本目录已有示例（source split）
该仓库已经暴露了 source-split 相关 ABI：

- CRTC property：
  - `source_split_en`（range property）

- Plane properties：
  - `source_split`（range property，通常承载用户态传入的结构体指针/句柄）
  - `layer_side_prop`（enum）

- Panel DT 能力：
  - `dsi-panel-source-split-enable` 在 `dsi_panel.c` 中解析到 `panel_info->is_source_split`。

- 内核 enable 标志：
  - `dpu_source_split_init()` 从 primary connector 获取 panel info 并设置全局 enable flag。

**经验法则**：新增特性的状态必须完整地体现在 atomic state（含 blob）中，使其既能在 `atomic_check` 校验，也能在 commit 中被重复回放（replay）。

## 5) 改动应该落在哪（实用导航）
- 新增 KMS property / state 字段：
  - 在 `dpu_crtc_state` 或 `dpu_plane_state` 中增加存储（`dpu_crtc.h` / `dpu_plane.h`）。
  - 在 `*_init()` 中创建 property（可参考 `dpu_crtc.c`、`dpu_plane.c`）。
  - 实现 `atomic_set_property` / `atomic_get_property` 处理。
  - 若为结构化数据，优先使用 DRM blob；UAPI struct 放在合适的 include/uapi 路径并保持 ABI 兼容。

- 硬件编程：
  - 高层编排：在 CRTC/plane 的 commit helper 中完成。
  - 底层寄存器写入：放在 `dpu/hw/**` 的 ops 中。

- Panel / DT 解析：
  - `dpu/dsi/dsi_panel.c` 负责从 DT binding 解析到 panel info。

## 6) 调试与可观测性（observability）
- 优先复用既有日志/trace 基础设施（如 `DPU_*` 宏、`dpu_trace.h` 中使用到的 tracepoint）。
- 面向开发者的控制优先放在 debugfs/procfs（限调试/bring-up 场景）；若能用 DRM property 表达，不要用 sysfs 作为生产 ABI。

## 7) 测试清单（最低要求）
修改 kernel display 代码后，至少覆盖：

- Modeset 回归：开机 → 首次 modeset → 连续多次 atomic commit。
- 热插拔/链路变化（DP 相关）。
- Suspend/Resume 与 panel 上下电序列（DSI 相关）。
- 多刷新率模式（60/90/120）如平台支持。
- 特性 ABI 验证：
  - source-split 面板：DT flag → 内核 enable → CRTC `source_split_en` 与 plane 相关 property 正确生效。
- 回归保障：非该特性的面板行为不变（默认关闭）。

---

## TODO（如需要可补充）
- 本仓库/产品的具体 out-of-tree 构建命令（依赖 Android/内核集成环境）。
- debugfs 节点路径与推荐的 tracing 命令（若项目内有统一规范）。
