#ifndef _WF_SMMU_H_
#define _WF_SMMU_H_

#include <linux/skbuff.h>

#define WF_SMMU_TBU_BYPASS    (0)
#define WF_SMMU_SAGE_1        (1)
#define WF_SMMU_SAGE_1_2      (3)

#define WF_OF_SMMU_TBU_NAME "smmu-tbu-name"
#define WF_OF_SMMU_STAGE "pcie-smmu-stage"
#define WF_OF_SMMU_POWER_CTRL "smmu-power-ctrl"

struct platform_device;

struct wf_smmu_context {
	dma_addr_t iova;
	uint32_t flags;
};

enum wf_smmu_flag {
	WF_SMMU_FLAG_UNMAP = 1 << 0,
	WF_SMMU_FLAG_MAP_ERROR = 1 << 1,
	WF_SMMU_FLAG_PP_ERROR = 1 << 2,
};

#define wf_smmu_context(_p) \
	((struct wf_smmu_context*)(&(((struct sk_buff *)(_p))->cb[0])))

/* _p is sk_buff */
#define wf_smmu_skb_get_iova(_p) \
	(wf_smmu_context(_p)->iova)

#define wf_smmu_skb_set_iova(_p, _a) \
	((wf_smmu_context(_p)->iova = (dma_addr_t)(_a)))

#define wf_smmu_skb_get_flags(_p) \
	(wf_smmu_context(_p)->flags)

#define wf_smmu_skb_clear_flags(_p) \
	((wf_smmu_context(_p)->flags = 0))

#define wf_smmu_skb_set_flag(_p, _f) \
	((wf_smmu_context(_p)->flags |= (_f)))

#define wf_smmu_skb_is_flag(_p, _f) \
	((wf_smmu_context(_p)->flags & (_f)))

#define wf_smmu_skb_set_unmap(_p) \
	(wf_smmu_skb_set_flag((_p), WF_SMMU_FLAG_UNMAP))

#define wf_smmu_skb_set_map_error(_p) \
	(wf_smmu_skb_set_flag((_p), WF_SMMU_FLAG_MAP_ERROR))

#define wf_smmu_skb_set_pp_error(_p) \
	(wf_smmu_skb_set_flag((_p), WF_SMMU_FLAG_PP_ERROR))

/* _f is uint32_t flags */
#define wf_smmu_unmap(_f) \
	((_f) & WF_SMMU_FLAG_UNMAP)

#define wf_smmu_map_error(_f) \
	((_f) & WF_SMMU_FLAG_MAP_ERROR)

#define wf_smmu_pp_error(_f) \
	((_f) & WF_SMMU_FLAG_PP_ERROR)

/* _p is skbuff */
#define wf_smmu_skb_unmap(_p) \
	(wf_smmu_skb_is_flag((_p), WF_SMMU_FLAG_UNMAP))

#define wf_smmu_skb_map_error(_p) \
	(wf_smmu_skb_is_flag((_p), WF_SMMU_FLAG_MAP_ERROR))

#define wf_smmu_skb_pp_error(_p) \
	(wf_smmu_skb_is_flag((_p), WF_SMMU_FLAG_PP_ERROR))

int wf_smmu_power_on(struct platform_device *);
void wf_smmu_power_off(struct platform_device *);
int wf_smmu_static_map(struct platform_device *, phys_addr_t, size_t);
int wf_smmu_static_unmap(struct platform_device *, phys_addr_t, size_t);
int halSmmuStaticMap(struct platform_device *);
void wf_smmu_register_connsys_cbs(void);
void wf_smmu_unregister_connsys_cbs(void);

#endif
