
/*
 * Copyright (C) 2025 XiaoMi, Inc.
 *
 */
#ifndef _XR_NPU_ADDR_DEFINE_H_
#define _XR_NPU_ADDR_DEFINE_H_

#define NPU_ANDROID_SID             2
#define NPU_DRM_SID                 42

#define NPU_ANDROID_SSID_START      23
#define NPU_VDSP_HEAP_SSID          (NPU_ANDROID_SSID_START + 0)
#define NPU_MCU_HEAP_SSID           (NPU_ANDROID_SSID_START + 1)
#define NPU_DRM_ERASE_TASK_SSID     (NPU_ANDROID_SSID_START + 2)
#define NPU_BELL_HEAP_0_SSID        (NPU_ANDROID_SSID_START + 3)
#define NPU_BELL_HEAP_1_SSID        (NPU_ANDROID_SSID_START + 4)
#define NPU_BELL_HEAP_2_SSID        (NPU_ANDROID_SSID_START + 5)
#define NPU_BELL_HEAP_3_SSID        (NPU_ANDROID_SSID_START + 6)
#define NPU_BELL_HEAP_4_SSID        (NPU_ANDROID_SSID_START + 7)
#define NPU_BELL_HEAP_5_SSID        (NPU_ANDROID_SSID_START + 8)
#define NPU_BELL_HEAP_6_SSID        (NPU_ANDROID_SSID_START + 9)
#define NPU_BELL_HEAP_7_SSID        (NPU_ANDROID_SSID_START + 10)
#define NPU_BELL_HEAP_8_SSID        (NPU_ANDROID_SSID_START + 11)
#define NPU_BELL_HEAP_9_SSID        (NPU_ANDROID_SSID_START + 12)
#define NPU_BELL_DRM_SSID           (NPU_ANDROID_SSID_START + 13)

#define NPU_VDSP_HEAP_DOMAIN_ID             0x80
#define NPU_MCU_HEAP_DOMAIN_ID              0x81
#define NPU_DRM_ERASE_TASK_CP_DOMAIN_ID     0x82
#define NPU_DRM_ERASE_TASK_CU_DOMAIN_ID     0x83

#define NPU_BELL_HEAP_0_CP_DOMAIN_ID        0x90
#define NPU_BELL_HEAP_1_CP_DOMAIN_ID        0x91
#define NPU_BELL_HEAP_2_CP_DOMAIN_ID        0x92
#define NPU_BELL_HEAP_3_CP_DOMAIN_ID        0x93
#define NPU_BELL_HEAP_4_CP_DOMAIN_ID        0x94
#define NPU_BELL_HEAP_5_CP_DOMAIN_ID        0x95
#define NPU_BELL_HEAP_6_CP_DOMAIN_ID        0x96
#define NPU_BELL_HEAP_7_CP_DOMAIN_ID        0x97
#define NPU_BELL_HEAP_8_CP_DOMAIN_ID        0x98
#define NPU_BELL_HEAP_9_CP_DOMAIN_ID        0x99
#define NPU_BELL_DRM_CP_DOMAIN_ID           0x9A

#define NPU_BELL_HEAP_0_CU_DOMAIN_ID        0xA0
#define NPU_BELL_HEAP_1_CU_DOMAIN_ID        0xA1
#define NPU_BELL_HEAP_2_CU_DOMAIN_ID        0xA2
#define NPU_BELL_HEAP_3_CU_DOMAIN_ID        0xA3
#define NPU_BELL_HEAP_4_CU_DOMAIN_ID        0xA4
#define NPU_BELL_HEAP_5_CU_DOMAIN_ID        0xA5
#define NPU_BELL_HEAP_6_CU_DOMAIN_ID        0xA6
#define NPU_BELL_HEAP_7_CU_DOMAIN_ID        0xA7
#define NPU_BELL_HEAP_8_CU_DOMAIN_ID        0xA8
#define NPU_BELL_HEAP_9_CU_DOMAIN_ID        0xA9
#define NPU_BELL_DRM_CU_DOMAIN_ID           0xAA

#define ERASE_TASK_BIN_ALL_NAME     "npu_builtin_erase_all.bin"
#define ERASE_TASK_BIN_ALL_ADDR     0x62000000
#define ERASE_TASK_BIN_ALL_SIZE_HEX 0x106000
#define ERASE_TASK_BIN_ALL_SIZE     1073152
#define ERASE_TASK_BIN_NUM          1

#define ERASE_TASK_BIN_COUNT 5

#define ERASE_TASK_BIN0_NAME         "npu_builtin_erase_0.bin"
#define ERASE_TASK_BIN0_ADDR         0x62000000
#define ERASE_TASK_BIN0_SIZE_HEX     0x80
#define ERASE_TASK_BIN0_LEN          128
#define ERASE_TASK_BIN0_END          0x6200007f

#define ERASE_TASK_BIN1_NAME         "npu_builtin_erase_1.bin"
#define ERASE_TASK_BIN1_ADDR         0x62013000
#define ERASE_TASK_BIN1_SIZE_HEX     0x77900
#define ERASE_TASK_BIN1_LEN          489728
#define ERASE_TASK_BIN1_END          0x6208a8ff

#define ERASE_TASK_BIN2_NAME         "npu_builtin_erase_2.bin"
#define ERASE_TASK_BIN2_ADDR         0x6208b000
#define ERASE_TASK_BIN2_SIZE_HEX     0x77900
#define ERASE_TASK_BIN2_LEN          489728
#define ERASE_TASK_BIN2_END          0x621028ff

#define ERASE_TASK_BIN3_NAME         "npu_builtin_erase_3.bin"
#define ERASE_TASK_BIN3_ADDR         0x62103000
#define ERASE_TASK_BIN3_SIZE_HEX     0x160
#define ERASE_TASK_BIN3_LEN          352
#define ERASE_TASK_BIN3_END          0x6210315f

#define ERASE_TASK_BIN4_NAME         "npu_builtin_erase_4.bin"
#define ERASE_TASK_BIN4_ADDR         0x62104000
#define ERASE_TASK_BIN4_SIZE_HEX     0x40
#define ERASE_TASK_BIN4_LEN          64
#define ERASE_TASK_BIN4_END          0x6210403f

#endif
