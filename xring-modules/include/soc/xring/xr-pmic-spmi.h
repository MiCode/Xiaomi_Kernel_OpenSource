/* SPDX-License-Identifier: GPL-2.0-only */

#ifndef XR_PMIC_SPMI_HEADER_H
#define XR_PMIC_SPMI_HEADER_H

#define MAIN_PMIC_SLAVE_ID            0xF

#if IS_ENABLED(CONFIG_XRING_PMIC_SPMI)
int xr_pmic_reg_read(unsigned int reg, unsigned int *val);

int xr_pmic_reg_write(unsigned int reg, unsigned int val);

int xr_pmic_reg_bulk_read(unsigned int reg, void *val, size_t val_count);

int xr_pmic_reg_bulk_write(unsigned int reg, const void *val, size_t val_count);

int xr_pmic_sec_reg_read(unsigned int sid, unsigned int reg, unsigned int *val);
int xr_pmic_sec_reg_write(unsigned int sid, unsigned int reg, unsigned int val);

#else
static inline int xr_pmic_reg_read(unsigned int reg, unsigned int *val)
{
	return 0;
}

static inline int xr_pmic_reg_write(unsigned int reg, unsigned int val)
{
	return 0;
}

static inline int xr_pmic_reg_bulk_read(unsigned int reg, void *val, size_t val_count)
{
	return 0;
}

static inline int xr_pmic_reg_bulk_write(unsigned int reg, const void *val, size_t val_count)
{
	return 0;
}

static inline int xr_pmic_sec_reg_read(unsigned int sid, unsigned int reg, unsigned int *val)
{
	return 0;
}

static inline int xr_pmic_sec_reg_write(unsigned int sid, unsigned int reg, unsigned int val)
{
	return 0;
}
#endif

#endif
