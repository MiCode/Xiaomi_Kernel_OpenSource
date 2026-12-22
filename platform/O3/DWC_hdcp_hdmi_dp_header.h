
#define hpi_host_if_BaseAddress 0x0

#define FW_INFO_0 (hpi_host_if_BaseAddress + 0x8)
#define FW_INFO_0_RegisterSize 32
#define FW_INFO_0_RegisterResetValue 0x0
#define FW_INFO_0_RegisterResetMask 0xffffffff

#define FW_INFO_0_INFO_BitAddressOffset 0
#define FW_INFO_0_INFO_RegisterSize 32

#define FW_INFO_1 (hpi_host_if_BaseAddress + 0xc)
#define FW_INFO_1_RegisterSize 32
#define FW_INFO_1_RegisterResetValue 0x0
#define FW_INFO_1_RegisterResetMask 0xffffffff

#define FW_INFO_1_INFO_BitAddressOffset 0
#define FW_INFO_1_INFO_RegisterSize 32

#define HOST_IRQ_EN (hpi_host_if_BaseAddress + 0x10)
#define HOST_IRQ_EN_RegisterSize 32
#define HOST_IRQ_EN_RegisterResetValue 0x0
#define HOST_IRQ_EN_RegisterResetMask 0xffffffff

#define HOST_IRQ_EN_USER_BitAddressOffset 0
#define HOST_IRQ_EN_USER_RegisterSize 16

#define HOST_IRQ_EN_MB_MSG_BitAddressOffset 16
#define HOST_IRQ_EN_MB_MSG_RegisterSize 1

#define HOST_IRQ_EN_MB_RTN_BitAddressOffset 17
#define HOST_IRQ_EN_MB_RTN_RegisterSize 1

#define HOST_IRQ_EN_OOB_BitAddressOffset 20
#define HOST_IRQ_EN_OOB_RegisterSize 1

#define HOST_IRQ_EN_ERR_BitAddressOffset 21
#define HOST_IRQ_EN_ERR_RegisterSize 1

#define HOST_IRQ_EN_GLBL_BitAddressOffset 31
#define HOST_IRQ_EN_GLBL_RegisterSize 1

#define HOST_IRQ_STAT (hpi_host_if_BaseAddress + 0x14)
#define HOST_IRQ_STAT_RegisterSize 32
#define HOST_IRQ_STAT_RegisterResetValue 0x0
#define HOST_IRQ_STAT_RegisterResetMask 0xffffffff

#define HOST_IRQ_STAT_USER_BitAddressOffset 0
#define HOST_IRQ_STAT_USER_RegisterSize 16

#define HOST_IRQ_STAT_MB_MSG_BitAddressOffset 16
#define HOST_IRQ_STAT_MB_MSG_RegisterSize 1

#define HOST_IRQ_STAT_MB_RTN_BitAddressOffset 17
#define HOST_IRQ_STAT_MB_RTN_RegisterSize 1

#define HOST_IRQ_STAT_OOB_BitAddressOffset 20
#define HOST_IRQ_STAT_OOB_RegisterSize 1

#define HOST_IRQ_STAT_ERR_BitAddressOffset 21
#define HOST_IRQ_STAT_ERR_RegisterSize 1

#define FW_ADDR (hpi_host_if_BaseAddress + 0x20)
#define FW_ADDR_RegisterSize 32
#define FW_ADDR_RegisterResetValue 0x0
#define FW_ADDR_RegisterResetMask 0xffffffff

#define FW_ADDR_PTR_BitAddressOffset 12
#define FW_ADDR_PTR_RegisterSize 20

#define HOST_CTRL (hpi_host_if_BaseAddress + 0x2c)
#define HOST_CTRL_RegisterSize 32
#define HOST_CTRL_RegisterResetValue 0x0
#define HOST_CTRL_RegisterResetMask 0xffffffff

#define HOST_CTRL_FW_VLD_BitAddressOffset 0
#define HOST_CTRL_FW_VLD_RegisterSize 1

#define HOST_MB_P0 (hpi_host_if_BaseAddress + 0x30)
#define HOST_MB_P0_RegisterSize 32
#define HOST_MB_P0_RegisterResetValue 0x0
#define HOST_MB_P0_RegisterResetMask 0xffffffff

#define HOST_MB_P0_PARAM_BitAddressOffset 0
#define HOST_MB_P0_PARAM_RegisterSize 32

#define HOST_MB_P1 (hpi_host_if_BaseAddress + 0x34)
#define HOST_MB_P1_RegisterSize 32
#define HOST_MB_P1_RegisterResetValue 0x0
#define HOST_MB_P1_RegisterResetMask 0xffffffff

#define HOST_MB_P1_PARAM_BitAddressOffset 0
#define HOST_MB_P1_PARAM_RegisterSize 32

#define HOST_MB_CTRL (hpi_host_if_BaseAddress + 0x38)
#define HOST_MB_CTRL_RegisterSize 32
#define HOST_MB_CTRL_RegisterResetValue 0x0
#define HOST_MB_CTRL_RegisterResetMask 0xffffffff

#define HOST_MB_CTRL_CMD_BitAddressOffset 0
#define HOST_MB_CTRL_CMD_RegisterSize 16

#define HOST_MB_OWN (hpi_host_if_BaseAddress + 0x3c)
#define HOST_MB_OWN_RegisterSize 32
#define HOST_MB_OWN_RegisterResetValue 0x0
#define HOST_MB_OWN_RegisterResetMask 0xffffffff

#define HOST_MB_OWN_OWN_BitAddressOffset 0
#define HOST_MB_OWN_OWN_RegisterSize 1

#define CPU_MB_P0 (hpi_host_if_BaseAddress + 0x40)
#define CPU_MB_P0_RegisterSize 32
#define CPU_MB_P0_RegisterResetValue 0x0
#define CPU_MB_P0_RegisterResetMask 0xffffffff

#define CPU_MB_P0_PARAM_BitAddressOffset 0
#define CPU_MB_P0_PARAM_RegisterSize 32

#define CPU_MB_P1 (hpi_host_if_BaseAddress + 0x44)
#define CPU_MB_P1_RegisterSize 32
#define CPU_MB_P1_RegisterResetValue 0x0
#define CPU_MB_P1_RegisterResetMask 0xffffffff

#define CPU_MB_P1_PARAM_BitAddressOffset 0
#define CPU_MB_P1_PARAM_RegisterSize 32

#define CPU_MB_CTRL (hpi_host_if_BaseAddress + 0x48)
#define CPU_MB_CTRL_RegisterSize 32
#define CPU_MB_CTRL_RegisterResetValue 0x0
#define CPU_MB_CTRL_RegisterResetMask 0xffffffff

#define CPU_MB_CTRL_CMD_BitAddressOffset 0
#define CPU_MB_CTRL_CMD_RegisterSize 16

#define CPU_MB_OWN (hpi_host_if_BaseAddress + 0x4c)
#define CPU_MB_OWN_RegisterSize 32
#define CPU_MB_OWN_RegisterResetValue 0x0
#define CPU_MB_OWN_RegisterResetMask 0xffffffff

#define CPU_MB_OWN_OWN_BitAddressOffset 0
#define CPU_MB_OWN_OWN_RegisterSize 1

#define OOB_STAT (hpi_host_if_BaseAddress + 0x5c)
#define OOB_STAT_RegisterSize 32
#define OOB_STAT_RegisterResetValue 0x0
#define OOB_STAT_RegisterResetMask 0xffffffff

#define OOB_STAT_STAT_BitAddressOffset 0
#define OOB_STAT_STAT_RegisterSize 32

#define ERR_STAT (hpi_host_if_BaseAddress + 0x60)
#define ERR_STAT_RegisterSize 32
#define ERR_STAT_RegisterResetValue 0x0
#define ERR_STAT_RegisterResetMask 0xffffffff

#define ERR_STAT_STAT_BitAddressOffset 0
#define ERR_STAT_STAT_RegisterSize 32

#define USER_NOTIFY (hpi_host_if_BaseAddress + 0x64)
#define USER_NOTIFY_RegisterSize 32
#define USER_NOTIFY_RegisterResetValue 0x0
#define USER_NOTIFY_RegisterResetMask 0xffffffff

#define USER_NOTIFY_IDX_BitAddressOffset 0
#define USER_NOTIFY_IDX_RegisterSize 16

#define VERSION_0 (hpi_host_if_BaseAddress + 0x70)
#define VERSION_0_RegisterSize 32
#define VERSION_0_RegisterResetValue 0x31
#define VERSION_0_RegisterResetMask 0xffffffff

#define VERSION_0_MINOR_BitAddressOffset 0
#define VERSION_0_MINOR_RegisterSize 4

#define VERSION_0_MAJOR_BitAddressOffset 4
#define VERSION_0_MAJOR_RegisterSize 4

#define VERSION_0_EPN_BitAddressOffset 16
#define VERSION_0_EPN_RegisterSize 16
