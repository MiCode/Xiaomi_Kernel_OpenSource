#include <soc/xring/xring_smmu_wrapper.h>
#include "gl_os.h"
#include "mt66xx_reg.h"
#include "wfsmmu.h"

#if defined (CFG_XRING_SMMU_S1) || defined (CFG_XRING_SMMU_S2)

#define WFSMMU_LOOP_COUNT (10)

#if IS_ENABLED(CONFIG_XRING_SMMU)
/* weak __attribute__: for smmu module dep in ddk */
extern int xring_smmu_tcu_ctrl(struct device *,
	enum xring_smmu_tcu_option) __attribute__((weak));
extern int xring_smmu_tbu_ctrl(struct device *, char *,
	enum xring_smmu_tbu_option) __attribute__((weak));
extern size_t xring_smmu_iommu_unmap(struct iommu_domain *,
		unsigned long, size_t) __attribute__((weak));
extern size_t xring_smmu_iommu_map(struct iommu_domain *, unsigned long,
		phys_addr_t, size_t, int, gfp_t) __attribute__((weak));
#endif

/*
 * dev: pointer of struct device
 * onoff: true = power on; false = power off
 * count: retry count
 */
static int wf_smmu_tcu_power_ctrl(struct device *dev, bool onoff, size_t count)
{
	enum xring_smmu_tcu_option option = onoff ?
		XRING_SMMU_TCU_POWER_ON : XRING_SMMU_TCU_POWER_OFF;
	int ret = -1;

	while (count-- > 0) {
		ret = xring_smmu_tcu_ctrl(dev, option);
		if (ret == 0)
			break;
		kalMsleep(1);
		DBGLOG(INIT, DEBUG, "tcu power %s failed, retry[%d]\n",
			onoff ?  "on" : "off", count);
	}

	return ret;
}

static int wf_smmu_tbu_power_ctrl(struct device *dev, char *tbu_name,
		bool onoff, size_t count)
{
	int ret = -1;
	enum xring_smmu_tbu_option option = onoff ?
		XRING_SMMU_TBU_POWER_ON : XRING_SMMU_TBU_POWER_OFF;

	while (count-- > 0) {
		ret = xring_smmu_tbu_ctrl(dev, tbu_name, option);
		if (ret == 0)
			break;
		kalMsleep(1);
		DBGLOG(INIT, DEBUG, "tbu power %s failed, retry[%d]\n",
			onoff ?  "on" : "off", count);
	}

	return ret;
}

int wf_smmu_power_on(struct platform_device *pdev)
{
	struct mt66xx_hif_driver_data *prDriverData;
	struct mt66xx_chip_info *prChipInfo;
	int ret;

	prDriverData = platform_get_drvdata(pdev);
	prChipInfo = prDriverData->chip_info;

	if (prChipInfo->smmu_stage == WF_SMMU_TBU_BYPASS)
		return 0;

	ret = wf_smmu_tcu_power_ctrl(&pdev->dev, true, WFSMMU_LOOP_COUNT);

	if (ret) {
		DBGLOG(INIT, ERROR, "power on wifi pcie tcu fail:%d\n", ret);
		return -1;
	}

	ret = wf_smmu_tbu_power_ctrl(&pdev->dev, (char *)prChipInfo->smmu_tbu_name,
			true, WFSMMU_LOOP_COUNT);
	if (ret) {
		DBGLOG(INIT, ERROR, "power on pcie tbu %s fail\n",
			prChipInfo->smmu_tbu_name);
		goto smmu_tcu_power_off;
	}

	DBGLOG(INIT, DEBUG, "power on tcu/tbu(%s) OK\n",
		prChipInfo->smmu_tbu_name);

	return 0;

smmu_tcu_power_off:
	ret = wf_smmu_tcu_power_ctrl(&pdev->dev, false, WFSMMU_LOOP_COUNT);
	if (ret)
		DBGLOG(INIT, ERROR, "power off tcu fail %d\n", ret);

	return -1;
}

void wf_smmu_power_off(struct platform_device *pdev)
{
	struct mt66xx_hif_driver_data *prDriverData;
	struct mt66xx_chip_info *prChipInfo;
	int ret;

	prDriverData = platform_get_drvdata(pdev);
	prChipInfo = prDriverData->chip_info;

	if (prChipInfo->smmu_stage == WF_SMMU_TBU_BYPASS)
		return;

	ret = wf_smmu_tbu_power_ctrl(&pdev->dev, (char *)prChipInfo->smmu_tbu_name,
			false, WFSMMU_LOOP_COUNT);
	if (ret)
		DBGLOG(INIT, ERROR, "power off pcie tbu(%s) fail: %d\n",
			prChipInfo->smmu_tbu_name, ret);

	ret = wf_smmu_tcu_power_ctrl(&pdev->dev, false, WFSMMU_LOOP_COUNT);
	if (ret)
		DBGLOG(INIT, ERROR, "power off pcie tcu fail: %d\n", ret);

	DBGLOG(INIT, DEBUG, "power off tcu/tbu(%s) %s\n",
		prChipInfo->smmu_tbu_name, ret == 0 ? "okay" : "failed");

}

/* iova static map: paddr = iova */
int wf_smmu_static_map(struct platform_device *pdev, phys_addr_t paddr, size_t len)
{
	struct iommu_domain *domain;
	int prot = IOMMU_READ | IOMMU_WRITE;

	if (!pdev)
		return -1;

	domain = iommu_get_domain_for_dev(&pdev->dev);

	if (xring_smmu_iommu_map(domain, paddr, paddr, len, prot, GFP_KERNEL))
		return -1;

	DBGLOG(INIT, DEBUG, "wf smmu map OK: [0x%llx]->[0x%llx]\n", paddr, paddr);

	return 0;
}

int wf_smmu_static_unmap(struct platform_device *pdev, phys_addr_t iova, size_t len)
{
	struct iommu_domain *domain;

	if (!pdev)
		return -1;

	domain = iommu_get_domain_for_dev(&pdev->dev);

	if (xring_smmu_iommu_unmap(domain, iova, len))
		return 0;

	DBGLOG(INIT, DEBUG, "wf smmu unmap failed\n");

	return -1;
}

#endif
