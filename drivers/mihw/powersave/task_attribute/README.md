
# MIUI Task Attribute Scheduler - Cluster Packing Optimizer
## Table of Contents
- [Overview](#overview)
- [Modification Summary](#modification-summary)
- [Architecture](#architecture)
- [Configuration Parameters](#configuration-parameters)
- [Algorithm Details](#algorithm-details)
- [Debugging Guide](#debugging-guide)
- [Usage Examples](#usage-examples)
- [Troubleshooting](#troubleshooting)
---
## Overview
The Cluster Packing Optimizer is a kernel module (`task_attribute.ko`) that provides intelligent cluster packing decisions to the WALT scheduler. It addresses CPU0 overload, improves energy efficiency, and reduces unnecessary task migrations.
### Key Improvements
| Feature | Description |
|---------|-------------|
| **CPU0 Overload Prevention** | Skips CPU0 for packing to distribute load evenly |
| **Task-Aware Filtering** | Only packs tasks with utilization below threshold |
| **Load Balancing** | Selects CPU with lowest utilization and nr_running |
| **Cache Locality** | Sticky behavior keeps lightly-loaded tasks on prev_cpu |
| **Migration Throttling** | Prevents excessive task thrashing |
| **Frequency Awareness** | Avoids packing to high-frequency CPUs |
| **Run-Time Configurable** | All parameters adjustable via sysctl |
---
## Modification Summary
### Files Modified
| File | Changes |
|------|---------|
| `kernel/sched/walt/core_ctl.c` | Removed `#ifdef CONFIG_MI_TASK_ATTRIBUTE` wrapper from `oem_corectl_cpu_busy()` |
| `kernel/sched/walt/walt_cfs.c` | Exported helper functions for task_attribute module use under `CONFIG_MI_TASK_ATTRIBUTE` |
| `drivers/mihw/powersave/task_attribute/task_attribute.c` | Complete load-aware cluster packing implementation |
| `drivers/mihw/powersave/task_attribute/task_attribute.h` | Public interface with mode enum definitions |
### Symbol Export Fix (core_ctl.c)
**Problem**: `task_attribute.ko` couldn't find `oem_corectl_cpu_busy` symbol.
**Solution**: Removed `#ifdef CONFIG_MI_TASK_ATTRIBUTE` wrapper (lines 138-162), so function is always compiled and exported.
### Helper Function Export (walt_cfs.c)
To enable load-aware decisions, the scheduler exports these helper functions via function pointers:
```c
// In task_attribute.c:
extern unsigned long (*get_cpu_util)(int cpu);
extern unsigned long (*get_capacity_orig_of)(int cpu);
extern unsigned long (*get_task_util)(struct task_struct *p);
extern unsigned long (*get_arch_scale_freq_capacity)(int cpu);
```
These are initialized in `walt_cfs_init()` under `CONFIG_MI_TASK_ATTRIBUTE`.
---
## Architecture
```
+-------------------------------------------------------+
|              WALT Scheduler (kernel/sched/walt)       |
+-------------------------------------------------------+
|  walt_find_and_choose_cluster_packing_cpu()          |
|              |                                        |
|              v                                        |
|  miui_walt_cluster_packing_decision()                |
|  (task_attribute.ko)                                  |
|              |                                        |
|      ┌───────┴──────────────────────────────────┐   |
|      │ Exported helper functions (via ptr):       │   |
|      │ - get_cpu_util(cpu)                       │   |
|      │ - get_task_util(p)                         │   |
|      │ - get_capacity_orig_of(cpu)                  │   |
|      │ - get_arch_scale_freq_capacity(cpu)          │   |
|      └──────────────────────────────────────────┘   |
|                                                        │
|      ┌──────────────────────────────────────┐       │
|      │  Decision Making:                      │       │
|      │  1. Task util threshold check         │       │
|      │  2. Sticky prev_cpu check             │       │       │
      │   3. Migration throttle check            │       │
+----------------------------------------------------------+       │
|      │             4. CPU suitability check        │       │
|      │                - CPU load (util%)         │       │
|      │                - nr_running             │       │
|      │                - Frequency              │       │
|      │                - Online/unhalted        │       │
|      │             5. Mode-specific strategy│       │
|      └────────────────────────────────────┘       │
|                                                        │
|  /proc/sys/task_attribute/ (User configuration)        │
+----------------------------------------------------------+
```
---
## Configuration Parameters
All parameters are located under `/proc/sys/task_attribute/`.
### Main Feature Control
| Parameter | Type | Default | Range | Description |
|-----------|------|---------|-------|-------------|
| `sys_miui_power_enhance` | uint | 0 | 0-INT_MAX | Feature bitmask. BIT(2) enables cluster packing |
### Cluster Packing Parameters
| Parameter | Type | Default | Range | Description |
|-----------|------|---------|-------|-------------|
| `cluster_packing_enabled_globally` | uint | 1 | 0-1 | Global enable/disable |
| `cluster_packing_mode` | uint | 3 | 0-3 | Mode (0=disabled, 1=simple, 2=balanced, 3=adaptive) |
| `cluster_packing_util_threshold` | uint | 30 | 0-100 | Max task util % for packing |
| `cluster_packing_cpu_load_threshold` | uint | 60 | 0-100 | Max CPU util % for target |
| `cluster_packing_freq_threshold` | uint | 45 | 0-100 | Max CPU freq % for packing |
| `cluster_packing_sticky_enabled` | uint | 1 | 0-1 | Enable sticky prev_cpu behavior |
| `cluster_packing_sticky_threshold` | uint | 15 | 0-50 | prev_cpu util % to stay sticky |
| `cluster_packing_spread_threshold` | uint | 30 | 0-100 | prev_cpu util % to allow migration |
| `cluster_packing_skip_cpu0` | uint | 1 | 0-1 | Skip CPU0 for packing |
| `cluster_packing_migrate_throttle` | uint | 5000000 | 0-10000000 | Min time (ns) between migrations |
| `cluster_packing_debug` | uint | 0 | 0-1 | Enable debug logging |
---
## Algorithm Details
### Decision Flow
```
Task Wakeup
    |
    v
┌─────────────────────────────────────────────────────────────┐
│  1. Feature Check: MI_POWER_ENHANCE_CLUSTER_PACKING enabled?    │
└─────────────────────────────────────────────────────────────┘
                         │ NO ──→ Return original
                         ↓ YES
┌─────────────────────────────────────────────────────────────┐
│  2. Global Enable: cluster_packing_enabled_globally = 1?    │
└─────────────────────────────────────────────────────────────┘
                         │ NO ──→ Return original
                         ↓ YES
┌─────────────────────────────────────────────────────────────┐
│  3. System State Check:                                     │
│     - Valid cluster (num_sched_clusters > 1)?                   │
│     - Not in max cluster?                                    │
│     - Helper functions available?                               │
└─────────────────────────────────────────────────────────────┘
                         │ NO ──→ Return original
                         ↓ YES
┌─────────────────────────────────────────────────────────────┐
│  4. Filter: Task util < cluster_packing_util_threshold?      │
│     Only pack small tasks (util < 30% by default)           │
└─────────────────────────────────────────────────────────────┘
                         │ NO ──→ Return original
                         ↓ YES
┌─────────────────────────────────────────────────────────────┐
│  5. Mode-Specific CPU Selection:                            │
│                                                              │
│  Mode 0 (DISABLED): Return original                          │
│                                                              │
│  Mode 1 (SIMPLE_SPREAD):                                    │
│    - Skip CPU0 if configured                              │
│    - Return next available CPU                              │
│                                                              │
│  Mode 2 (LOAD_BALANCED):                                   │
│    - Find CPU with lowest utilization                      │
│    - Check CPU load, nr_running, frequency                │
│    - Return best CPU                                        │
│                                                              │
│  Mode 3 (ADAPTIVE - Recommended):                          │
│    ↑ 6a. Sticky Check:                                     │
│        - prev_cpu util < sticky_threshold?                   │
│        - Task util < (sticky_threshold / 2)?                  │
│        - CPU is suitable?                                   │
│        → Return prev_cpu (cache locality)                   │
│                                                              │
│    ↑ 6b. Migration Throttle Check:                          │
│        - Time since last migration >= throttle_time?          │
│        - Else return prev_cpu (prevent thrashing)             │
│                                                              │
│    ↑ 6c. Load-Aware CPU Selection:                          │
│        - Find CPU with lowest util and nr_running             │
│        - Apply CPU suitability checks                        │
│        - Return best_cpu                                     │
└─────────────────────────────────────────────────────────────┘
                         |
    v
┌─────────────────────────────────────────────────────────────┐
│  7. Final: Skip CPU0 if configured                          │
└─────────────────────────────────────────────────────────────┘
                         |
    v
Return best_cpu
```
### CPU Suitability Checks
A CPU is suitable for packing if ALL checks pass:
| Check | Threshold | Filter Out If... |
|-------|----------|----------------|
| Online | - | CPU not online |
| Unhalted | - | CPU in halt_mask |
| Allowed | - | CPU not in task's allowed cpus_ptr |
| CPU Load | < 60% | CPU busy with other work |
| nr_running | < 3 | Too many tasks running on CPU |
| Frequency | < 45% | CPU already at high frequency |
---
## Debugging Guide
### 1. Verify Module Loading
```bash
# Check if module is loaded
lsmod | grep task_attribute
# Check kernel logs
dmesg | grep task_attribute
# Expected:
# task_attribute: MIUI Task Attribute Scheduler module init
# task_attribute: module loaded successfully
# task_attribute: sysctl available at /proc/sys/task_attribute/
```
### 2. Verify Sysctl Availability
```bash
# List parameters
ls /proc/sys/task_attribute/cluster_packing_*
# Expected output:
# cluster_packing_enabled_globally
# cluster_packing_mode
# cluster_packing_util_threshold
# cluster_packing_cpu_load_threshold
# cluster_packing_nr_running_limit
# cluster_packing_freq_threshold
# cluster_packing_sticky_enabled
# cluster_packing_sticky_threshold
# cluster_packing_spread_threshold
# cluster_packing_skip_cpu0
# cluster_packing_migrate_throttle
# cluster_packing_debug
```
### 3. Enable Adaptive Mode (Recommended)
```bash
# Enable cluster packing
echo 4 > /proc/sys/task_attribute/sys_miui_power_enhance
# Set adaptive mode (recommended)
echo 3 > /proc/sys/task_attribute/cluster_packing_mode
# Optional: Enable debug logging
echo 1 > /proc/sys/task_attribute/cluster_packing_debug
# View debug output
dmesg -w | grep task_attribute
```
### 4. Monitor CPU Load Distribution
```bash
# Per-CPU utilization
cat /proc/stat | grep "^cpu"
# Watch CPU utilization over time
watch -n 1 'cat /proc/stat | head -8'
```
---
## Usage Examples
### 1. Enable Adaptive Mode (Recommended for Most Scenarios)
```bash
# Enable cluster packing feature (BIT 2)
echo 4 > /proc/sys/task_attribute/sys_miui_power_enhance
# Set adaptive mode (sticky + load-aware)
echo 3 > /proc/sys/task_attribute/cluster_packing_mode
# Default tuning values (well-balanced):
# util_threshold=30, cpu_load_threshold=60, freq_threshold=45
# sticky_enabled=1, sticky_threshold=15, spread_threshold=30
# max_nr_running=3, migrate_throttle=5ms
```
### 2. Simple CPU0 Skip Mode (Low Overhead)
```bash
echo 4 > /proc/sys/task_attribute/sys_miui_power_enhance
echo 1 > /proc/sys/task_attribute/cluster_packing_mode
echo 1 > /proc/sys/task_attribute/cluster_packing_skip_cpu0
```
### 3. Load Balanced Mode (Aggressive Load Balancing)
```bash
echo 4 > /proc/sys/task_attribute/sys_miui_power_enhance
echo 2 > /proc/sys/task_attribute/cluster_packing_mode
# Lower thresholds for more aggressive packing
echo 25 > /proc/sys/task_attribute/cluster_packing_util_threshold
echo 70 > /proc/sys/task_attribute/cluster_packing_cpu_load_threshold
echo 50 > /proc/sys/task_attribute/cluster_packing_freq_threshold
```
### 4 Scenario-Based Tuning
| Scenario | Mode | Key Parameters | Rationale |
|----------|------|----------------|-----------|
| Daily Use | Adaptive (3) | Default values | Balanced |
| Gaming | Balanced (2) | util_threshold=25, freq_threshold=50 | Performance |
| Battery Saving | Adaptive (3) | util_threshold=20, nr_running_limit=2 | More aggressive packing |
| CPU0 Overload Fix | Simple (1) | skip_cpu0=1 | Simple fix |
| Debugging | Any | debug=1 | Logging enabled |
---
## Troubleshooting
### Issue 1: Module not loading / Symbol not found
**Symptom**: `modpost: "oem_corectl_cpu_busy" [task_attribute.ko] undefined!`
**Solution**:
- Verify `core_ctl.c` has `#ifdef CONFIG_MI_TASK_ATTRIBUTE` wrapper removed (lines 138-162)
- Verify `walt_cfs.c` exports helper functions under `CONFIG_MI_TASK_ATTRIBUTE`
### Issue 2: No load awareness behavior
**Symptom**: Behaves like simple mode even in balanced/adaptive mode
**Debug Steps**:
```bash
# Check if helper functions are available
# Check dmesg for: "Helper functions unavailable"
dmesg | grep task_attribute
# Verify module mode
cat /proc/sys/task_attribute/cluster_packing_mode
```
**Fix**: The scheduler must have helper functions exported. Rebuild kernel with `CONFIG_MI_TASK_ATTRIBUTE` enabled.
### Issue 3: CPU0 still overloaded
**Debug Steps**:
```bash
# Check skip_cpu0 setting
cat /proc/sys/task_attribute/cluster_packing_skip_cpu0
# Check mode (should be 1, 2, or 3)
cat /proc/sys/task_attribute/cluster_packing_mode
# Enable debug to see decisions
echo 1 > /proc/sys/task_attribute/cluster_packing_debug
dmesg | grep task_attribute
```
**Fix**:
- Set `cluster_packing_skip_cpu0=1`
- Set `cluster_packing_mode=3` (Adaptive)
- Check if cluster packing is actually being called
### Issue 4: Too many migrations
**Debug Steps**:
```bash
# Check migrate throttle
cat /proc/sys/task_attribute/cluster_packing_migrate_throttle
# Check sticky threshold
cat /proc/sys/task_attribute/cluster_packing_sticky_threshold
# Check sticky enabled
cat /proc/sys/task_attribute/cluster_packing_sticky_enabled
```
**Fix**:
- Increase `cluster_packing_migrate_throttle` (e.g., 8000000ns for 8ms)
- Set `cluster_packing_sticky_enabled=1`
- Increase `cluster_packing_sticky_threshold` (e.g., 20%)
---
## Implementation Design
### Why Module-Based Design?
1. **Separation of Concerns**: Policy in module, scheduling logic in scheduler
2. **Runtime Configuration**: Adjust without kernel rebuild
3. **Maintainability**: Independent updates
4. **No Scheduler Coupling**: Minimal risk to critical scheduler paths
### Architecture Benefits
```
Scheduler Core (kernel/sched/walt)
    |
    | Exported via function pointers
    v
+---------------------------+
| task_attribute.ko       | <--- User config (/proc/sys/...)
|---------------------------+      |
| - Policy decisions     |      |
| - Load awareness       |      |
| - Migration throttling |
+---------------------------+
```
### Limitations
- Cannot directly access all scheduler internal structures
- Limited to what can be exported via function pointers
- Complex load-aware decisions still primarily in scheduler core
---
## API Reference
### Main Exported Function
```c
/**
 * miui_walt_cluster_packing_decision - Choose optimal packing CPU
 * @packing_cpu: Current candidate packing CPU
 * @cluster_id: Current cluster ID
 * @num_sched_clusters: Total number of scheduling clusters
 * @unhalted_cpus: Mask of unhalted, active CPUs
 * @p: Task to pack
 *
 * Return: best_cpu for packing, or -1 if packing disabled
 */
int miui_walt_cluster_packing_decision(
    int packing_cpu,
    int cluster_id,
    int num_sched_clusters,
    const struct cpumask *unhalted_cpus,
    struct task_struct *p
);
```
### Mode Enum
```c
enum cluster_packing_mode {
    CLUSTER_PACKING_MODE_DISABLED = 0,      /* No packing */
    CLUSTER_PACKING_MODE_SIMPLE_SPREAD = 1, /* Simple CPU0 skip */
    CLUSTER_PACKING_MODE_LOAD_BALANCED = 2, /* Load-aware selection */
    CLUSTER_PACKING_MODE_ADAPTIVE = 3,       /* Sticky + load-aware */
};
```
---
## Parameter Tuning Guide
### Quick Start (Adaptive Mode)
| Parameter | Recommended Value | Reason |
|----------|-------------------|--------|
| `cluster_packing_mode` | 3 | Balanced: sticky + load aware |
| `cluster_packing_util_threshold` | 30 | Pack only small tasks |
| `cluster_packing_cpu_load_threshold` | 60 | Avoid busy CPUs |
| `cluster_packing_sticky_threshold` | 15 | Keep lightly loaded tasks |
| `cluster_packing_migrate_throttle` | 5000000 | 5ms throttle |
### Performance vs Energy Trade-off
| Goal | Parameters Shift Toward |
|------|------------------------|
| Better Performance | Lower util_threshold, higher cpu_load_threshold, lower sticky_threshold |
| Better Energy | Higher util_threshold, lower cpu_load_threshold, higher sticky_threshold |
| Less Migration | Higher migrate_throttle, higher sticky_threshold |
---
## Revision History
| Version | Date | Changes |
|---------|------|---------|
| 2.1 | 2024 | Load-aware implementation with scheduler helper functions |
| 2.0 | 2024 | Initial module version |
| 1.0 | 2024 | First implementation |
---
## Contact
For questions or issues related to this module, contact the module owner or scheduling team.
