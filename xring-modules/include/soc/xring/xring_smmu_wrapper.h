/* SPDX-License-Identifier: GPL-2.0 */

#ifndef __XRING_SMMU_WRAPPER_H__
#define __XRING_SMMU_WRAPPER_H__

#include <linux/dma-buf.h>
#include <linux/iommu.h>
#include <linux/scatterlist.h>

#define IOMMU_S2 (1 << 6)
#define IOMMU_ATOMIC (1 << 7)
#if IS_ENABLED(CONFIG_XRING_SLC)
#define IOMMU_PROT_PARTID_SHIFT				8
#define IOMMU_PROT_PARTID_BITS				0xF
#define IOMMU_PARTID					(IOMMU_PROT_PARTID_BITS << IOMMU_PROT_PARTID_SHIFT)
#endif

enum xring_smmu_tcu_option {
	XRING_SMMU_TCU_POWER_ON = 0,
	XRING_SMMU_TCU_POWER_OFF,
};

enum xring_smmu_tbu_option {
	XRING_SMMU_TBU_POWER_ON = 0,
	XRING_SMMU_TBU_POWER_OFF,
};

enum xring_smmu_ste_state_option {
	XRING_SMMU_STE_STREAM_BYPASS = 0,
	XRING_SMMU_STE_ENABLE,
};

enum xring_smmu_tbu_bypass_option {
	XRING_SMMU_TBU_BYPASS_ENABLE = 0,
	XRING_SMMU_TBU_BYPASS_DISABLE,
};

#if IS_ENABLED(CONFIG_XRING_SMMU)
int xring_smmu_tcu_ctrl(struct device *dev, enum xring_smmu_tcu_option option);
int xring_smmu_tbu_ctrl(struct device *dev, char *tbu_name, enum xring_smmu_tbu_option option);
#ifdef CONFIG_XRING_O3_SMMU_ENABLE
int xring_smmu_create_ste(struct device *dev, int sid, int ssid,
					enum xring_smmu_ste_state_option option);
int xring_smmu_tbu_bypass(struct device *dev, char *tbu_bypass_name,
					enum xring_smmu_tbu_bypass_option option);
#endif

size_t xring_smmu_iommu_unmap(struct iommu_domain *domain,
		unsigned long iova, size_t size);

size_t xring_smmu_iommu_map(struct iommu_domain *domain, unsigned long iova,
		phys_addr_t paddr, size_t size, int prot, gfp_t gfp);

ssize_t xring_smmu_iommu_map_sgtable(struct iommu_domain *domain,
		unsigned long iova, struct sg_table *sgt, int prot);

size_t xring_smmu_iommu_unmap_sgtable(struct iommu_domain *domain,
	unsigned long iova, struct sg_table *sgt);

#ifndef CONFIG_XRING_O3_SMMU_ENABLE
int xring_smmu_sid_set(struct device *dev, char *sid_name, int sid, int ssid, int ssidv);
#endif

#else

static inline int xring_smmu_tcu_ctrl(struct device *dev, enum xring_smmu_tcu_option option) { return 0; }
static inline int xring_smmu_tbu_ctrl(struct device *dev, char *tbu_name, enum xring_smmu_tbu_option option) { return 0; }
static inline int xring_smmu_create_ste(struct device *dev, int sid, int ssid,
					enum xring_smmu_ste_state_option option)
{
	return 0;
}
static inline int xring_smmu_tbu_bypass(struct device *dev, char *tbu_bypass_name,
					enum xring_smmu_tbu_bypass_option option)
{
	return 0;
}

static inline size_t xring_smmu_iommu_unmap(struct iommu_domain *domain,
		unsigned long iova, size_t size)
{
	return 0;
}

static inline size_t xring_smmu_iommu_map(struct iommu_domain *domain, unsigned long iova,
		phys_addr_t paddr, size_t size, int prot, gfp_t gfp)
{
	return 0;
}

static inline ssize_t xring_smmu_iommu_map_sgtable(struct iommu_domain *domain,
		unsigned long iova, struct sg_table *sgt, int prot)
{
	return 0;
}

static inline size_t xring_smmu_iommu_unmap_sgtable(struct iommu_domain *domain,
	unsigned long iova, struct sg_table *sgt)
{
	return 0;
}

static inline int xring_smmu_sid_set(struct device *dev, char *sid_name, int sid, int ssid, int ssidv)
{
	return 0;
}

#endif /* CONFIG_XRING_SMMU */

#endif
