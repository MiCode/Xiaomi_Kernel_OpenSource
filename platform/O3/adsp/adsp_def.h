/*
 * Copyright (C) 2023-2025 XiaoMi, Inc.
 *
 *
 */
 #ifndef __ADSP_DEF_H__
 #define __ADSP_DEF_H__

 #define DDR_DATA_BUS_WIDTH		39
 #define DMMU_PAGE_SHIFT		12
 #define ADSP_BOOT_ADDR_DDR		0x60000120
 #define ADSP_BOOT_ADDR_TCM		0x44000260
 #define ADSP_DMMU_WND_ADDR		0x60000000
 #define ADSP_DMMU_WND_LEN		0x00A00000
 #define ADSP_COLD_STATE_FREQ_TD 	557060000UL

 #define HI				1UL
 #define LO				0UL
 #define HI_N(nbit)			((HI << (nbit)) - 1)
 #define LO_N(nbit)			(LO << (nbit))
 #define BE(shift, v)			((v) << (shift))
 #define BES(shift, n, v)		((v) ? ((1UL << (n)) - 1) << (shift) : 0)
 #define BM(shift)			(1UL << (shift))
 #define BMS(shift, n)			(((1UL << (n)) - 1) << (shift))
 #define BMRW_SHIFT			16UL
 #define BMRW_MASK(nbit)		((HI << (nbit)) - 1)
 #define BMRW_VAL(shift, nbit, val)	(((BMRW_MASK(nbit) << BMRW_SHIFT) | ((val) & BMRW_MASK(nbit))) << (shift))
 #define BMRW_HI_N(shift, nbit)		(BMRW_VAL(shift, nbit, HI_N(nbit)))
 #define BMRW_LO_N(shift, nbit)		(BMRW_VAL(shift, nbit, LO_N(nbit)))
 #define BMRW_LO(shift)			(((1UL << BMRW_SHIFT) + 0) << (shift))
 #define BMRW_HI(shift)			(((1UL << BMRW_SHIFT) + 1) << (shift))
 #define reg_rd(addr)			getreg32(addr)
 #define reg_wr(addr, val)		putreg32((val), (addr))
 #define reg_set_bit(addr, shift)	putreg32(getreg32(addr) | BIT(shift), (addr))
 #define reg_clr_bit(addr, shift)	putreg32(getreg32(addr) & ~BIT(shift), (addr))

 #define BM_BITS(mask, value)		(((mask) << BMRW_SHIFT) | ((mask) & (value)))

 #define ADSP_REG_TIMEOUT_US		1000

 static inline s32 reg_exp(u32 addr, u32 mask, u32 exp)
 {
         s32 timeout = ADSP_REG_TIMEOUT_US;
         u32 value;

         while (timeout-- > 0) {
                 value = reg_rd(addr);
                 value &= mask;
                 if (value == exp)
                         return OK;
                 up_udelay(1);
         }
         adsp_err("addr 0x%x exp 0x%x value 0x%x", addr, exp, value);
         return ERROR;
 }

 #endif
