
/*
 * Copyright (C) 2026 XiaoMi, Inc.
 *
 */
#ifndef _XR_NPU_FUNC_CONFIG_DEF_H_
#define _XR_NPU_FUNC_CONFIG_DEF_H_

#define NPU_DRM_USE_SMMU_MASTER 0

#if NPU_DRM_USE_SMMU_MASTER
#define NPU_DRM_SMMU_MASTER
#else
#define NPU_DRM_PMPU_SLAVE
#endif

#endif
