
#define nist_trng_controller_BaseAddress 0x0

#define CTRL (nist_trng_controller_BaseAddress + 0x0)
#define CTRL_RegisterSize 32
#define CTRL_RegisterResetValue 0x0
#define CTRL_RegisterResetMask 0xffffffff

#define CTRL_CMD_BitAddressOffset 0
#define CTRL_CMD_RegisterSize 4

#define MODE (nist_trng_controller_BaseAddress + 0x4)
#define MODE_RegisterSize 32
#define MODE_RegisterResetValue 0x161
#define MODE_RegisterResetMask 0xffffffff

#define MODE_SEC_ALG_BitAddressOffset 0
#define MODE_SEC_ALG_RegisterSize 1

#define MODE_PRED_RESIST_BitAddressOffset 3
#define MODE_PRED_RESIST_RegisterSize 1

#define MODE_ADDIN_PRESENT_BitAddressOffset 4
#define MODE_ADDIN_PRESENT_RegisterSize 1

#define MODE_KAT_VEC_BitAddressOffset 5
#define MODE_KAT_VEC_RegisterSize 2

#define MODE_KAT_SEL_BitAddressOffset 7
#define MODE_KAT_SEL_RegisterSize 2

#define SMODE (nist_trng_controller_BaseAddress + 0x8)
#define SMODE_RegisterSize 32
#define SMODE_RegisterResetValue 0x2a
#define SMODE_RegisterResetMask 0xffffffff

#define SMODE_NONCE_BitAddressOffset 0
#define SMODE_NONCE_RegisterSize 1

#define SMODE_MISSION_MODE_BitAddressOffset 1
#define SMODE_MISSION_MODE_RegisterSize 1

#define SMODE_MAX_REJECTS_BitAddressOffset 2
#define SMODE_MAX_REJECTS_RegisterSize 8

#define SMODE_INDIV_HT_DISABLE_BitAddressOffset 16
#define SMODE_INDIV_HT_DISABLE_RegisterSize 8

#define SMODE_NOISE_COLLECT_BitAddressOffset 31
#define SMODE_NOISE_COLLECT_RegisterSize 1

#define STAT (nist_trng_controller_BaseAddress + 0xc)
#define STAT_RegisterSize 32
#define STAT_RegisterResetValue 0x450
#define STAT_RegisterResetMask 0xffffffff

#define STAT_LAST_CMD_BitAddressOffset 0
#define STAT_LAST_CMD_RegisterSize 4

#define STAT_SEC_ALG_BitAddressOffset 4
#define STAT_SEC_ALG_RegisterSize 1

#define STAT_NONCE_MODE_BitAddressOffset 5
#define STAT_NONCE_MODE_RegisterSize 1

#define STAT_MISSION_MODE_BitAddressOffset 6
#define STAT_MISSION_MODE_RegisterSize 1

#define STAT_DRBG_STATE_BitAddressOffset 7
#define STAT_DRBG_STATE_RegisterSize 2

#define STAT_STARTUP_TEST_STUCK_BitAddressOffset 9
#define STAT_STARTUP_TEST_STUCK_RegisterSize 1

#define STAT_STARTUP_TEST_IN_PROG_BitAddressOffset 10
#define STAT_STARTUP_TEST_IN_PROG_RegisterSize 1

#define STAT_BUSY_BitAddressOffset 31
#define STAT_BUSY_RegisterSize 1

#define IE (nist_trng_controller_BaseAddress + 0x10)
#define IE_RegisterSize 32
#define IE_RegisterResetValue 0x0
#define IE_RegisterResetMask 0xffffffff

#define IE_ZEROIZED_BitAddressOffset 0
#define IE_ZEROIZED_RegisterSize 1

#define IE_KAT_COMPLETED_BitAddressOffset 1
#define IE_KAT_COMPLETED_RegisterSize 1

#define IE_NOISE_RDY_BitAddressOffset 2
#define IE_NOISE_RDY_RegisterSize 1

#define IE_ALARMS_BitAddressOffset 3
#define IE_ALARMS_RegisterSize 1

#define IE_DONE_BitAddressOffset 4
#define IE_DONE_RegisterSize 1

#define IE_GLBL_BitAddressOffset 31
#define IE_GLBL_RegisterSize 1

#define ISTAT (nist_trng_controller_BaseAddress + 0x14)
#define ISTAT_RegisterSize 32
#define ISTAT_RegisterResetValue 0x0
#define ISTAT_RegisterResetMask 0xffffffff

#define ISTAT_ZEROIZED_BitAddressOffset 0
#define ISTAT_ZEROIZED_RegisterSize 1

#define ISTAT_KAT_COMPLETED_BitAddressOffset 1
#define ISTAT_KAT_COMPLETED_RegisterSize 1

#define ISTAT_NOISE_RDY_BitAddressOffset 2
#define ISTAT_NOISE_RDY_RegisterSize 1

#define ISTAT_ALARMS_BitAddressOffset 3
#define ISTAT_ALARMS_RegisterSize 1

#define ISTAT_DONE_BitAddressOffset 4
#define ISTAT_DONE_RegisterSize 1

#define ALARMS (nist_trng_controller_BaseAddress + 0x18)
#define ALARMS_RegisterSize 32
#define ALARMS_RegisterResetValue 0x0
#define ALARMS_RegisterResetMask 0xffffffff

#define ALARMS_FAILED_TEST_ID_BitAddressOffset 0
#define ALARMS_FAILED_TEST_ID_RegisterSize 4

#define ALARMS_ILLEGAL_CMD_SEQ_BitAddressOffset 4
#define ALARMS_ILLEGAL_CMD_SEQ_RegisterSize 1

#define ALARMS_FAILED_SEED_ST_HT_BitAddressOffset 5
#define ALARMS_FAILED_SEED_ST_HT_RegisterSize 1

#define COREKIT_REL (nist_trng_controller_BaseAddress + 0x1c)
#define COREKIT_REL_RegisterSize 32
#define COREKIT_REL_RegisterResetValue 0x320a
#define COREKIT_REL_RegisterResetMask 0xffffffff

#define COREKIT_REL_REL_NUM_BitAddressOffset 0
#define COREKIT_REL_REL_NUM_RegisterSize 16

#define COREKIT_REL_EXT_VER_BitAddressOffset 16
#define COREKIT_REL_EXT_VER_RegisterSize 8

#define COREKIT_REL_EXT_ENUM_BitAddressOffset 28
#define COREKIT_REL_EXT_ENUM_RegisterSize 4

#define FEATURES (nist_trng_controller_BaseAddress + 0x20)
#define FEATURES_RegisterSize 32
#define FEATURES_RegisterResetValue 0x201
#define FEATURES_RegisterResetMask 0xffffffff

#define FEATURES_SECURE_RST_STATE_BitAddressOffset 0
#define FEATURES_SECURE_RST_STATE_RegisterSize 1

#define FEATURES_DIAG_LEVEL_ST_HLT_BitAddressOffset 1
#define FEATURES_DIAG_LEVEL_ST_HLT_RegisterSize 3

#define FEATURES_DIAG_LEVEL_CLP800_BitAddressOffset 4
#define FEATURES_DIAG_LEVEL_CLP800_RegisterSize 3

#define FEATURES_DIAG_LEVEL_NS_BitAddressOffset 7
#define FEATURES_DIAG_LEVEL_NS_RegisterSize 1

#define FEATURES_PS_PRESENT_BitAddressOffset 8
#define FEATURES_PS_PRESENT_RegisterSize 1

#define FEATURES_AES_256_BitAddressOffset 9
#define FEATURES_AES_256_RegisterSize 1

#define RAND0 (nist_trng_controller_BaseAddress + 0x24)
#define RAND0_RegisterSize 32
#define RAND0_RegisterResetValue 0x0
#define RAND0_RegisterResetMask 0xffffffff

#define RAND0_RAND_BitAddressOffset 0
#define RAND0_RAND_RegisterSize 32

#define RAND1 (nist_trng_controller_BaseAddress + 0x28)
#define RAND1_RegisterSize 32
#define RAND1_RegisterResetValue 0x0
#define RAND1_RegisterResetMask 0xffffffff

#define RAND1_RAND_BitAddressOffset 0
#define RAND1_RAND_RegisterSize 32

#define RAND2 (nist_trng_controller_BaseAddress + 0x2c)
#define RAND2_RegisterSize 32
#define RAND2_RegisterResetValue 0x0
#define RAND2_RegisterResetMask 0xffffffff

#define RAND2_RAND_BitAddressOffset 0
#define RAND2_RAND_RegisterSize 32

#define RAND3 (nist_trng_controller_BaseAddress + 0x30)
#define RAND3_RegisterSize 32
#define RAND3_RegisterResetValue 0x0
#define RAND3_RegisterResetMask 0xffffffff

#define RAND3_RAND_BitAddressOffset 0
#define RAND3_RAND_RegisterSize 32

#define NPA_DATA0 (nist_trng_controller_BaseAddress + 0x34)
#define NPA_DATA0_RegisterSize 32
#define NPA_DATA0_RegisterResetValue 0x0
#define NPA_DATA0_RegisterResetMask 0xffffffff

#define NPA_DATA0_NPA_DATA_BitAddressOffset 0
#define NPA_DATA0_NPA_DATA_RegisterSize 32

#define NPA_DATA1 (nist_trng_controller_BaseAddress + 0x38)
#define NPA_DATA1_RegisterSize 32
#define NPA_DATA1_RegisterResetValue 0x0
#define NPA_DATA1_RegisterResetMask 0xffffffff

#define NPA_DATA1_NPA_DATA_BitAddressOffset 0
#define NPA_DATA1_NPA_DATA_RegisterSize 32

#define NPA_DATA2 (nist_trng_controller_BaseAddress + 0x3c)
#define NPA_DATA2_RegisterSize 32
#define NPA_DATA2_RegisterResetValue 0x0
#define NPA_DATA2_RegisterResetMask 0xffffffff

#define NPA_DATA2_NPA_DATA_BitAddressOffset 0
#define NPA_DATA2_NPA_DATA_RegisterSize 32

#define NPA_DATA3 (nist_trng_controller_BaseAddress + 0x40)
#define NPA_DATA3_RegisterSize 32
#define NPA_DATA3_RegisterResetValue 0x0
#define NPA_DATA3_RegisterResetMask 0xffffffff

#define NPA_DATA3_NPA_DATA_BitAddressOffset 0
#define NPA_DATA3_NPA_DATA_RegisterSize 32

#define NPA_DATA4 (nist_trng_controller_BaseAddress + 0x44)
#define NPA_DATA4_RegisterSize 32
#define NPA_DATA4_RegisterResetValue 0x0
#define NPA_DATA4_RegisterResetMask 0xffffffff

#define NPA_DATA4_NPA_DATA_BitAddressOffset 0
#define NPA_DATA4_NPA_DATA_RegisterSize 32

#define NPA_DATA5 (nist_trng_controller_BaseAddress + 0x48)
#define NPA_DATA5_RegisterSize 32
#define NPA_DATA5_RegisterResetValue 0x0
#define NPA_DATA5_RegisterResetMask 0xffffffff

#define NPA_DATA5_NPA_DATA_BitAddressOffset 0
#define NPA_DATA5_NPA_DATA_RegisterSize 32

#define NPA_DATA6 (nist_trng_controller_BaseAddress + 0x4c)
#define NPA_DATA6_RegisterSize 32
#define NPA_DATA6_RegisterResetValue 0x0
#define NPA_DATA6_RegisterResetMask 0xffffffff

#define NPA_DATA6_NPA_DATA_BitAddressOffset 0
#define NPA_DATA6_NPA_DATA_RegisterSize 32

#define NPA_DATA7 (nist_trng_controller_BaseAddress + 0x50)
#define NPA_DATA7_RegisterSize 32
#define NPA_DATA7_RegisterResetValue 0x0
#define NPA_DATA7_RegisterResetMask 0xffffffff

#define NPA_DATA7_NPA_DATA_BitAddressOffset 0
#define NPA_DATA7_NPA_DATA_RegisterSize 32

#define NPA_DATA8 (nist_trng_controller_BaseAddress + 0x54)
#define NPA_DATA8_RegisterSize 32
#define NPA_DATA8_RegisterResetValue 0x0
#define NPA_DATA8_RegisterResetMask 0xffffffff

#define NPA_DATA8_NPA_DATA_BitAddressOffset 0
#define NPA_DATA8_NPA_DATA_RegisterSize 32

#define NPA_DATA9 (nist_trng_controller_BaseAddress + 0x58)
#define NPA_DATA9_RegisterSize 32
#define NPA_DATA9_RegisterResetValue 0x0
#define NPA_DATA9_RegisterResetMask 0xffffffff

#define NPA_DATA9_NPA_DATA_BitAddressOffset 0
#define NPA_DATA9_NPA_DATA_RegisterSize 32

#define NPA_DATA10 (nist_trng_controller_BaseAddress + 0x5c)
#define NPA_DATA10_RegisterSize 32
#define NPA_DATA10_RegisterResetValue 0x0
#define NPA_DATA10_RegisterResetMask 0xffffffff

#define NPA_DATA10_NPA_DATA_BitAddressOffset 0
#define NPA_DATA10_NPA_DATA_RegisterSize 32

#define NPA_DATA11 (nist_trng_controller_BaseAddress + 0x60)
#define NPA_DATA11_RegisterSize 32
#define NPA_DATA11_RegisterResetValue 0x0
#define NPA_DATA11_RegisterResetMask 0xffffffff

#define NPA_DATA11_NPA_DATA_BitAddressOffset 0
#define NPA_DATA11_NPA_DATA_RegisterSize 32

#define NPA_DATA12 (nist_trng_controller_BaseAddress + 0x64)
#define NPA_DATA12_RegisterSize 32
#define NPA_DATA12_RegisterResetValue 0x0
#define NPA_DATA12_RegisterResetMask 0xffffffff

#define NPA_DATA12_NPA_DATA_BitAddressOffset 0
#define NPA_DATA12_NPA_DATA_RegisterSize 32

#define NPA_DATA13 (nist_trng_controller_BaseAddress + 0x68)
#define NPA_DATA13_RegisterSize 32
#define NPA_DATA13_RegisterResetValue 0x0
#define NPA_DATA13_RegisterResetMask 0xffffffff

#define NPA_DATA13_NPA_DATA_BitAddressOffset 0
#define NPA_DATA13_NPA_DATA_RegisterSize 32

#define NPA_DATA14 (nist_trng_controller_BaseAddress + 0x6c)
#define NPA_DATA14_RegisterSize 32
#define NPA_DATA14_RegisterResetValue 0x0
#define NPA_DATA14_RegisterResetMask 0xffffffff

#define NPA_DATA14_NPA_DATA_BitAddressOffset 0
#define NPA_DATA14_NPA_DATA_RegisterSize 32

#define NPA_DATA15 (nist_trng_controller_BaseAddress + 0x70)
#define NPA_DATA15_RegisterSize 32
#define NPA_DATA15_RegisterResetValue 0x0
#define NPA_DATA15_RegisterResetMask 0xffffffff

#define NPA_DATA15_NPA_DATA_BitAddressOffset 0
#define NPA_DATA15_NPA_DATA_RegisterSize 32

#define SEED0 (nist_trng_controller_BaseAddress + 0x74)
#define SEED0_RegisterSize 32
#define SEED0_RegisterResetValue 0x0
#define SEED0_RegisterResetMask 0xffffffff

#define SEED0_SEED_BitAddressOffset 0
#define SEED0_SEED_RegisterSize 32

#define SEED1 (nist_trng_controller_BaseAddress + 0x78)
#define SEED1_RegisterSize 32
#define SEED1_RegisterResetValue 0x0
#define SEED1_RegisterResetMask 0xffffffff

#define SEED1_SEED_BitAddressOffset 0
#define SEED1_SEED_RegisterSize 32

#define SEED2 (nist_trng_controller_BaseAddress + 0x7c)
#define SEED2_RegisterSize 32
#define SEED2_RegisterResetValue 0x0
#define SEED2_RegisterResetMask 0xffffffff

#define SEED2_SEED_BitAddressOffset 0
#define SEED2_SEED_RegisterSize 32

#define SEED3 (nist_trng_controller_BaseAddress + 0x80)
#define SEED3_RegisterSize 32
#define SEED3_RegisterResetValue 0x0
#define SEED3_RegisterResetMask 0xffffffff

#define SEED3_SEED_BitAddressOffset 0
#define SEED3_SEED_RegisterSize 32

#define SEED4 (nist_trng_controller_BaseAddress + 0x84)
#define SEED4_RegisterSize 32
#define SEED4_RegisterResetValue 0x0
#define SEED4_RegisterResetMask 0xffffffff

#define SEED4_SEED_BitAddressOffset 0
#define SEED4_SEED_RegisterSize 32

#define SEED5 (nist_trng_controller_BaseAddress + 0x88)
#define SEED5_RegisterSize 32
#define SEED5_RegisterResetValue 0x0
#define SEED5_RegisterResetMask 0xffffffff

#define SEED5_SEED_BitAddressOffset 0
#define SEED5_SEED_RegisterSize 32

#define SEED6 (nist_trng_controller_BaseAddress + 0x8c)
#define SEED6_RegisterSize 32
#define SEED6_RegisterResetValue 0x0
#define SEED6_RegisterResetMask 0xffffffff

#define SEED6_SEED_BitAddressOffset 0
#define SEED6_SEED_RegisterSize 32

#define SEED7 (nist_trng_controller_BaseAddress + 0x90)
#define SEED7_RegisterSize 32
#define SEED7_RegisterResetValue 0x0
#define SEED7_RegisterResetMask 0xffffffff

#define SEED7_SEED_BitAddressOffset 0
#define SEED7_SEED_RegisterSize 32

#define SEED8 (nist_trng_controller_BaseAddress + 0x94)
#define SEED8_RegisterSize 32
#define SEED8_RegisterResetValue 0x0
#define SEED8_RegisterResetMask 0xffffffff

#define SEED8_SEED_BitAddressOffset 0
#define SEED8_SEED_RegisterSize 32

#define SEED9 (nist_trng_controller_BaseAddress + 0x98)
#define SEED9_RegisterSize 32
#define SEED9_RegisterResetValue 0x0
#define SEED9_RegisterResetMask 0xffffffff

#define SEED9_SEED_BitAddressOffset 0
#define SEED9_SEED_RegisterSize 32

#define SEED10 (nist_trng_controller_BaseAddress + 0x9c)
#define SEED10_RegisterSize 32
#define SEED10_RegisterResetValue 0x0
#define SEED10_RegisterResetMask 0xffffffff

#define SEED10_SEED_BitAddressOffset 0
#define SEED10_SEED_RegisterSize 32

#define SEED11 (nist_trng_controller_BaseAddress + 0xa0)
#define SEED11_RegisterSize 32
#define SEED11_RegisterResetValue 0x0
#define SEED11_RegisterResetMask 0xffffffff

#define SEED11_SEED_BitAddressOffset 0
#define SEED11_SEED_RegisterSize 32

#define TIME_TO_SEED (nist_trng_controller_BaseAddress + 0xd0)
#define TIME_TO_SEED_RegisterSize 32
#define TIME_TO_SEED_RegisterResetValue 0x0
#define TIME_TO_SEED_RegisterResetMask 0xffffffff

#define TIME_TO_SEED_TTS_BitAddressOffset 0
#define TIME_TO_SEED_TTS_RegisterSize 32

#define BUILD_CFG0 (nist_trng_controller_BaseAddress + 0xf0)
#define BUILD_CFG0_RegisterSize 32
#define BUILD_CFG0_RegisterResetValue 0x3ec7
#define BUILD_CFG0_RegisterResetMask 0xffffffff

#define BUILD_CFG0_CORE_TYPE_BitAddressOffset 0
#define BUILD_CFG0_CORE_TYPE_RegisterSize 2

#define BUILD_CFG0_DIGITIZER_TYPE_BitAddressOffset 2
#define BUILD_CFG0_DIGITIZER_TYPE_RegisterSize 2

#define BUILD_CFG0_DIGITIZER_CNTR_WIDTH_BitAddressOffset 4
#define BUILD_CFG0_DIGITIZER_CNTR_WIDTH_RegisterSize 3

#define BUILD_CFG0_BG8_BitAddressOffset 7
#define BUILD_CFG0_BG8_RegisterSize 1

#define BUILD_CFG0_CDC_SYNC_DEPTH_BitAddressOffset 8
#define BUILD_CFG0_CDC_SYNC_DEPTH_RegisterSize 2

#define BUILD_CFG0_BACKGROUND_NOISE_BitAddressOffset 10
#define BUILD_CFG0_BACKGROUND_NOISE_RegisterSize 1

#define BUILD_CFG0_EDU_PRESENT_BitAddressOffset 11
#define BUILD_CFG0_EDU_PRESENT_RegisterSize 1

#define BUILD_CFG0_AES_DATAPATH_BitAddressOffset 12
#define BUILD_CFG0_AES_DATAPATH_RegisterSize 1

#define BUILD_CFG0_AES_MAX_KEY_SIZE_BitAddressOffset 13
#define BUILD_CFG0_AES_MAX_KEY_SIZE_RegisterSize 1

#define BUILD_CFG0_PERSONALIZATION_STR_BitAddressOffset 14
#define BUILD_CFG0_PERSONALIZATION_STR_RegisterSize 1

#define BUILD_CFG0_DIAGNOSTIC_LEVEL_BitAddressOffset 16
#define BUILD_CFG0_DIAGNOSTIC_LEVEL_RegisterSize 3

#define BUILD_CFG0_NS_DIAGNOSTIC_LEVEL_BitAddressOffset 19
#define BUILD_CFG0_NS_DIAGNOSTIC_LEVEL_RegisterSize 1

#define BUILD_CFG1 (nist_trng_controller_BaseAddress + 0xf4)
#define BUILD_CFG1_RegisterSize 32
#define BUILD_CFG1_RegisterResetValue 0x50890004
#define BUILD_CFG1_RegisterResetMask 0xffffffff

#define BUILD_CFG1_NUM_RAW_NOISE_BLKS_BitAddressOffset 0
#define BUILD_CFG1_NUM_RAW_NOISE_BLKS_RegisterSize 8

#define BUILD_CFG1_STICKY_STARTUP_BitAddressOffset 8
#define BUILD_CFG1_STICKY_STARTUP_RegisterSize 1

#define BUILD_CFG1_BYPASS_STARTUP_BitAddressOffset 9
#define BUILD_CFG1_BYPASS_STARTUP_RegisterSize 1

#define BUILD_CFG1_AUTO_CORRELATION_TEST_BitAddressOffset 12
#define BUILD_CFG1_AUTO_CORRELATION_TEST_RegisterSize 1

#define BUILD_CFG1_MONOBIT_TEST_BitAddressOffset 13
#define BUILD_CFG1_MONOBIT_TEST_RegisterSize 1

#define BUILD_CFG1_RUN_TEST_BitAddressOffset 14
#define BUILD_CFG1_RUN_TEST_RegisterSize 1

#define BUILD_CFG1_POKER_TEST_BitAddressOffset 15
#define BUILD_CFG1_POKER_TEST_RegisterSize 1

#define BUILD_CFG1_RAW_HT_ADAP_TEST_BitAddressOffset 16
#define BUILD_CFG1_RAW_HT_ADAP_TEST_RegisterSize 3

#define BUILD_CFG1_RAW_HT_REP_TEST_BitAddressOffset 19
#define BUILD_CFG1_RAW_HT_REP_TEST_RegisterSize 1

#define BUILD_CFG1_ENT_SRC_REP_SMPL_SIZE_BitAddressOffset 20
#define BUILD_CFG1_ENT_SRC_REP_SMPL_SIZE_RegisterSize 3

#define BUILD_CFG1_ENT_SRC_REP_TEST_BitAddressOffset 23
#define BUILD_CFG1_ENT_SRC_REP_TEST_RegisterSize 1

#define BUILD_CFG1_ENT_SRC_REP_MIN_ENTROPY_BitAddressOffset 24
#define BUILD_CFG1_ENT_SRC_REP_MIN_ENTROPY_RegisterSize 7

#define nist_edu_controller_BaseAddress 0x400

#define EDU_RNC_CTRL (nist_edu_controller_BaseAddress + 0x0)
#define EDU_RNC_CTRL_RegisterSize 32
#define EDU_RNC_CTRL_RegisterResetValue 0x0
#define EDU_RNC_CTRL_RegisterResetMask 0xffffffff

#define EDU_RNC_CTRL_ENABLE_BitAddressOffset 0
#define EDU_RNC_CTRL_ENABLE_RegisterSize 2

#define EDU_RNC_CTRL_AUTO_RESEED_BitAddressOffset 2
#define EDU_RNC_CTRL_AUTO_RESEED_RegisterSize 1

#define EDU_RESEED_CNTR (nist_edu_controller_BaseAddress + 0x8)
#define EDU_RESEED_CNTR_RegisterSize 24
#define EDU_RESEED_CNTR_RegisterResetValue 0xffffff
#define EDU_RESEED_CNTR_RegisterResetMask 0xffffff

#define EDU_RESEED_CNTR_COUNTER_BitAddressOffset 0
#define EDU_RESEED_CNTR_COUNTER_RegisterSize 24

#define EDU_STAT (nist_edu_controller_BaseAddress + 0x18)
#define EDU_STAT_RegisterSize 32
#define EDU_STAT_RegisterResetValue 0x2
#define EDU_STAT_RegisterResetMask 0xffffffff

#define EDU_STAT_FIFO_FULL_BitAddressOffset 0
#define EDU_STAT_FIFO_FULL_RegisterSize 1

#define EDU_STAT_FIFO_EMPTY_BitAddressOffset 1
#define EDU_STAT_FIFO_EMPTY_RegisterSize 1

#define EDU_STAT_RNC_ENABLED_BitAddressOffset 2
#define EDU_STAT_RNC_ENABLED_RegisterSize 1

#define EDU_STAT_RNC_BUSY_BitAddressOffset 3
#define EDU_STAT_RNC_BUSY_RegisterSize 1

#define EDU_STAT_FIFO_LEVEL_BitAddressOffset 24
#define EDU_STAT_FIFO_LEVEL_RegisterSize 8

#define EDU_IE (nist_edu_controller_BaseAddress + 0x20)
#define EDU_IE_RegisterSize 32
#define EDU_IE_RegisterResetValue 0x0
#define EDU_IE_RegisterResetMask 0xffffffff

#define EDU_IE_RESEED_REMINDER_EN_BitAddressOffset 0
#define EDU_IE_RESEED_REMINDER_EN_RegisterSize 1

#define EDU_IE_ACCESS_VIOL_EN_BitAddressOffset 1
#define EDU_IE_ACCESS_VIOL_EN_RegisterSize 1

#define EDU_IE_RNC_DRVN_OFFLINE_EN_BitAddressOffset 3
#define EDU_IE_RNC_DRVN_OFFLINE_EN_RegisterSize 1

#define EDU_IE_WAIT_EXP_TIMEOUT_EN_BitAddressOffset 4
#define EDU_IE_WAIT_EXP_TIMEOUT_EN_RegisterSize 1

#define EDU_IE_PRIVATE_VTRNG_EN_BitAddressOffset 5
#define EDU_IE_PRIVATE_VTRNG_EN_RegisterSize 1

#define EDU_IE_GLBL_EN_BitAddressOffset 31
#define EDU_IE_GLBL_EN_RegisterSize 1

#define EDU_ISTAT (nist_edu_controller_BaseAddress + 0x24)
#define EDU_ISTAT_RegisterSize 32
#define EDU_ISTAT_RegisterResetValue 0x0
#define EDU_ISTAT_RegisterResetMask 0xffffffff

#define EDU_ISTAT_RESEED_REMINDER_BitAddressOffset 0
#define EDU_ISTAT_RESEED_REMINDER_RegisterSize 1

#define EDU_ISTAT_ACCESS_VIOL_BitAddressOffset 1
#define EDU_ISTAT_ACCESS_VIOL_RegisterSize 1

#define EDU_ISTAT_RNC_DRVN_OFFLINE_BitAddressOffset 3
#define EDU_ISTAT_RNC_DRVN_OFFLINE_RegisterSize 1

#define EDU_ISTAT_WAIT_EXP_TIMEOUT_BitAddressOffset 4
#define EDU_ISTAT_WAIT_EXP_TIMEOUT_RegisterSize 1

#define EDU_ISTAT_PRIVATE_VTRNG_BitAddressOffset 5
#define EDU_ISTAT_PRIVATE_VTRNG_RegisterSize 1

#define EDU_BUILD_CFG0 (nist_edu_controller_BaseAddress + 0xb0)
#define EDU_BUILD_CFG0_RegisterSize 32
#define EDU_BUILD_CFG0_RegisterResetValue 0x42
#define EDU_BUILD_CFG0_RegisterResetMask 0xffffffff

#define EDU_BUILD_CFG0_FIFO_DEPTH_BitAddressOffset 0
#define EDU_BUILD_CFG0_FIFO_DEPTH_RegisterSize 3

#define EDU_BUILD_CFG0_RBC_CHANNELS_BitAddressOffset 4
#define EDU_BUILD_CFG0_RBC_CHANNELS_RegisterSize 2

#define EDU_BUILD_CFG0_ESM_CHANNEL_BitAddressOffset 6
#define EDU_BUILD_CFG0_ESM_CHANNEL_RegisterSize 1

#define EDU_BUILD_CFG0_PUBLIC_VTRNG_CHANNELS_BitAddressOffset 8
#define EDU_BUILD_CFG0_PUBLIC_VTRNG_CHANNELS_RegisterSize 4

#define EDU_BUILD_CFG0_RBC0_RATE_WIDTH_BitAddressOffset 12
#define EDU_BUILD_CFG0_RBC0_RATE_WIDTH_RegisterSize 3

#define EDU_BUILD_CFG0_RBC1_RATE_WIDTH_BitAddressOffset 16
#define EDU_BUILD_CFG0_RBC1_RATE_WIDTH_RegisterSize 3

#define EDU_BUILD_CFG0_RBC2_RATE_WIDTH_BitAddressOffset 20
#define EDU_BUILD_CFG0_RBC2_RATE_WIDTH_RegisterSize 3

#define VCTRL (nist_edu_controller_BaseAddress + 0xe0)
#define VCTRL_RegisterSize 32
#define VCTRL_RegisterResetValue 0x0
#define VCTRL_RegisterResetMask 0xffffffff

#define VCTRL_CMD_BitAddressOffset 0
#define VCTRL_CMD_RegisterSize 4

#define VSTAT (nist_edu_controller_BaseAddress + 0xe4)
#define VSTAT_RegisterSize 32
#define VSTAT_RegisterResetValue 0xc00000
#define VSTAT_RegisterResetMask 0xffffffff

#define VSTAT_LAST_CMD_BitAddressOffset 0
#define VSTAT_LAST_CMD_RegisterSize 4

#define VSTAT_CURRENT_CMD_BitAddressOffset 4
#define VSTAT_CURRENT_CMD_RegisterSize 4

#define VSTAT_SLICE_VLD0_BitAddressOffset 8
#define VSTAT_SLICE_VLD0_RegisterSize 1

#define VSTAT_SLICE_VLD1_BitAddressOffset 9
#define VSTAT_SLICE_VLD1_RegisterSize 1

#define VSTAT_SLICE_VLD2_BitAddressOffset 10
#define VSTAT_SLICE_VLD2_RegisterSize 1

#define VSTAT_SLICE_VLD3_BitAddressOffset 11
#define VSTAT_SLICE_VLD3_RegisterSize 1

#define VSTAT_SLICE_RWI0_BitAddressOffset 12
#define VSTAT_SLICE_RWI0_RegisterSize 1

#define VSTAT_SLICE_RWI1_BitAddressOffset 13
#define VSTAT_SLICE_RWI1_RegisterSize 1

#define VSTAT_SLICE_RWI2_BitAddressOffset 14
#define VSTAT_SLICE_RWI2_RegisterSize 1

#define VSTAT_SLICE_RWI3_BitAddressOffset 15
#define VSTAT_SLICE_RWI3_RegisterSize 1

#define VSTAT_RNC_FIFO_EMPTY_BitAddressOffset 22
#define VSTAT_RNC_FIFO_EMPTY_RegisterSize 1

#define VSTAT_BCKGRND_NOISE_BitAddressOffset 23
#define VSTAT_BCKGRND_NOISE_RegisterSize 1

#define VSTAT_ANY_RWI_BitAddressOffset 24
#define VSTAT_ANY_RWI_RegisterSize 1

#define VSTAT_SRWE_BitAddressOffset 25
#define VSTAT_SRWE_RegisterSize 1

#define VSTAT_RWUE_BitAddressOffset 27
#define VSTAT_RWUE_RegisterSize 1

#define VSTAT_SEED_ENUM_BitAddressOffset 28
#define VSTAT_SEED_ENUM_RegisterSize 2

#define VSTAT_RNC_ENABLED_BitAddressOffset 30
#define VSTAT_RNC_ENABLED_RegisterSize 1

#define VSTAT_BUSY_BitAddressOffset 31
#define VSTAT_BUSY_RegisterSize 1

#define VIE (nist_edu_controller_BaseAddress + 0xe8)
#define VIE_RegisterSize 32
#define VIE_RegisterResetValue 0x0
#define VIE_RegisterResetMask 0xffffffff

#define VIE_RAND_RDY_EN_BitAddressOffset 0
#define VIE_RAND_RDY_EN_RegisterSize 1

#define VIE_ALARM_EN_BitAddressOffset 1
#define VIE_ALARM_EN_RegisterSize 1

#define VIE_GLBL_EN_BitAddressOffset 31
#define VIE_GLBL_EN_RegisterSize 1

#define VISTAT (nist_edu_controller_BaseAddress + 0xec)
#define VISTAT_RegisterSize 32
#define VISTAT_RegisterResetValue 0x0
#define VISTAT_RegisterResetMask 0xffffffff

#define VISTAT_RAND_RDY_BitAddressOffset 0
#define VISTAT_RAND_RDY_RegisterSize 1

#define VISTAT_ALARM_BitAddressOffset 1
#define VISTAT_ALARM_RegisterSize 1

#define VRAND_0 (nist_edu_controller_BaseAddress + 0xf0)
#define VRAND_0_RegisterSize 32
#define VRAND_0_RegisterResetValue 0x0
#define VRAND_0_RegisterResetMask 0xffffffff

#define VRAND_0_RAND0_BitAddressOffset 0
#define VRAND_0_RAND0_RegisterSize 32

#define VRAND_1 (nist_edu_controller_BaseAddress + 0xf4)
#define VRAND_1_RegisterSize 32
#define VRAND_1_RegisterResetValue 0x0
#define VRAND_1_RegisterResetMask 0xffffffff

#define VRAND_1_RAND1_BitAddressOffset 0
#define VRAND_1_RAND1_RegisterSize 32

#define VRAND_2 (nist_edu_controller_BaseAddress + 0xf8)
#define VRAND_2_RegisterSize 32
#define VRAND_2_RegisterResetValue 0x0
#define VRAND_2_RegisterResetMask 0xffffffff

#define VRAND_2_RAND2_BitAddressOffset 0
#define VRAND_2_RAND2_RegisterSize 32

#define VRAND_3 (nist_edu_controller_BaseAddress + 0xfc)
#define VRAND_3_RegisterSize 32
#define VRAND_3_RegisterResetValue 0x0
#define VRAND_3_RegisterResetMask 0xffffffff

#define VRAND_3_RAND3_BitAddressOffset 0
#define VRAND_3_RAND3_RegisterSize 32
