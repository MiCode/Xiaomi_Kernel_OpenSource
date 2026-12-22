#pragma once
#include "memory_layout.h"
#include "dfx_memory_layout.h"
#define PLAT_BL2_BASE             0x5f800000
#define PLAT_BL2_SIZE             0x800000
#define PLAT_BL2_RAM_ADDR         PLAT_BL2_BASE
#define PLAT_BL2_RAM_SIZE         0x100000
#define BL2_CMDLINE_ADDR          (PLAT_BL2_RAM_ADDR + PLAT_BL2_RAM_SIZE)
#define BL2_CMDLINE_SIZE          0x1000
#define PLAT_BL2_RESERVE_ADDR     (BL2_CMDLINE_ADDR + BL2_CMDLINE_SIZE)
#define PLAT_BL2_NONSEC_SIZE      0x8000
#define PLAT_BL2_NONSEC_ADDR      (PLAT_BL2_BASE + PLAT_BL2_SIZE - PLAT_BL2_NONSEC_SIZE)
#define BL2_UEFI_SHMEM_ADDR         PLAT_BL2_NONSEC_ADDR
#define BL2_UEFI_SHMEM_SIZE         PLAT_BL2_NONSEC_SIZE
#define BL2_UEFI_SHMEM_NUM          8
#define BL2_LOG_BUFFER_ADDR         DFX_MEM_BL2_LOG_ADDR
#define BL2_LOG_BUFFER_SIZE         DFX_MEM_BL2_LOG_SIZE
