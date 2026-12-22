#include "gl_os.h"
#include "wlan_pinctrl.h"
#include "mt66xx_reg.h"
#include "precomp.h"
#include "gl_cmd_validate.h"
#include "xring_common.h"

#if (CFG_BYPASS_PMIC == 1)
#include "hwid.h"
#endif

uint32_t kalGetCpuBoostThreshold(struct mt66xx_chip_info *chip_info)
{
	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->GetCpuBoostThreshold)
		return 0;

	return chip_info->plat_ops->GetCpuBoostThreshold();
}

int32_t kalCheckTputLoad(struct ADAPTER *prAdapter,
			uint32_t u4CurrPerfLevel,
			uint32_t u4TarPerfLevel,
			int32_t i4Pending,
			uint32_t u4Used)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->CheckTputLoad)
		return 0;

	return chip_info->plat_ops->CheckTputLoad(prAdapter,
					u4CurrPerfLevel,
					u4TarPerfLevel,
					i4Pending,
					u4Used);
}

u_int8_t kalCheckBoostCpuMargin(struct ADAPTER *prAdapter)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->CheckBoostCpuMargin)
		return 0;

	return chip_info->plat_ops->CheckBoostCpuMargin(prAdapter);
}

void kalSetCpuBoost(struct ADAPTER *prAdapter,
		struct BOOST_INFO *prBoostInfo)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->SetCpuBoost)
		return;

	chip_info->plat_ops->SetCpuBoost(prAdapter, prBoostInfo);
}

int32_t kalBoostCpu(struct ADAPTER *prAdapter,
		    uint32_t u4TarPerfLevel,
		    uint32_t u4BoostCpuTh)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->BoostCpu)
		return 0;

	return chip_info->plat_ops->BoostCpu(prAdapter,
			u4TarPerfLevel, u4BoostCpuTh);
}

uint32_t kalGetEmiMetOffset(struct ADAPTER *prAdapter)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->GetEmiMetOffset)
		return 0;

	return chip_info->plat_ops->GetEmiMetOffset();
}

uint32_t kalGetProjectId(struct ADAPTER *prAdapter)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->GetProjectId)
		return 0;

	return chip_info->plat_ops->GetProjectId();
}

void kalSetEmiMetOffset(struct ADAPTER *prAdapter, uint32_t newEmiMetOffset)
{
	struct mt66xx_chip_info *chip_info;
	chip_info = prAdapter->chip_info;

	if (!chip_info || !chip_info->plat_ops ||
	    !chip_info->plat_ops->SetEmiMetOffset)
		return;

	chip_info->plat_ops->SetEmiMetOffset(newEmiMetOffset);
}

#if (CFG_BYPASS_PMIC == 1)
uint32_t get_pmic_reg(struct GLUE_INFO *prGlueInfo,
				char *pcCommand, int i4TotalLen)
{
	uint32_t rStatus = WLAN_STATUS_SUCCESS;
	struct ADAPTER *prAdapter = NULL;
	int32_t i4BytesWritten = 0;
	uint32_t u4BufLen = 0;
	uint32_t u2MsgSize = 0;
	uint32_t u4CmdLen = 0;
	uint32_t u4PrefixLen = 0;

	struct PARAM_CUSTOM_CHIP_CONFIG_STRUCT rChipConfigInfo = {0};

	if (!prGlueInfo || !prGlueInfo->prAdapter)
		return -1;

	prAdapter = prGlueInfo->prAdapter;

	DBGLOG(REQ, LOUD, "command is %s\n", pcCommand);

	u4CmdLen = kalStrnLen(pcCommand, i4TotalLen);
	u4PrefixLen = kalStrLen(CMD_GET_CHIP) + 1 /*space */;

	if (u4CmdLen > u4PrefixLen) {
		rChipConfigInfo.ucType = CHIP_CONFIG_TYPE_ASCII;
		/* rChipConfigInfo.u2MsgSize = kalStrnLen(apcArgv[1],
		 *                             CHIP_CONFIG_RESP_SIZE);
		 */
		rChipConfigInfo.u2MsgSize = u4CmdLen - u4PrefixLen;
		/* kalStrnCpy(rChipConfigInfo.aucCmd, apcArgv[1],
		 *            CHIP_CONFIG_RESP_SIZE);
		 */
		kalStrnCpy(rChipConfigInfo.aucCmd, pcCommand + u4PrefixLen,
			   CHIP_CONFIG_RESP_SIZE - 1);
		rChipConfigInfo.aucCmd[CHIP_CONFIG_RESP_SIZE - 1] = '\0';
		rStatus = kalIoctl(prGlueInfo, wlanoidQueryChipConfig,
				   &rChipConfigInfo, sizeof(rChipConfigInfo),
				   &u4BufLen);

		if (rStatus != WLAN_STATUS_SUCCESS) {
			DBGLOG(REQ, INFO, "%s: kalIoctl ret=%d\n", __func__,
			       rStatus);
			return -1;
		}

		/* Check respType */
		u2MsgSize = rChipConfigInfo.u2MsgSize;
		DBGLOG(REQ, INFO, "%s: RespTyep  %u\n", __func__,
		       rChipConfigInfo.ucRespType);
		DBGLOG(REQ, INFO, "%s: u2MsgSize %u\n", __func__,
		       rChipConfigInfo.u2MsgSize);

		if (u2MsgSize > sizeof(rChipConfigInfo.aucCmd)) {
			DBGLOG(REQ, INFO, "%s: u2MsgSize error ret=%u\n",
			       __func__, rChipConfigInfo.u2MsgSize);
			return -1;
		}

		if (u2MsgSize > 0) {

			if (rChipConfigInfo.ucRespType ==
			    CHIP_CONFIG_TYPE_ASCII) {
				i4BytesWritten =
				    kalSnprintf(pcCommand + i4BytesWritten,
					     i4TotalLen, "%s",
					     rChipConfigInfo.aucCmd);
			} else {
				uint32_t u4Length;
				uint32_t u4Line;

				if (rChipConfigInfo.ucRespType ==
				    CHIP_CONFIG_TYPE_MEM8) {
					uint8_t *pucStartAddr = NULL;

					pucStartAddr = (uint8_t *)
							rChipConfigInfo.aucCmd;
					/* align 16 bytes because one print line
					 * is 16 bytes
					 */
					u4Length = (((u2MsgSize + 15) >> 4))
									<< 4;
					u4Line = 0;
					priv_driver_get_chip_config_16(
						pucStartAddr, u4Length, u4Line,
						i4TotalLen, i4BytesWritten,
						pcCommand);
				} else {
					uint32_t *pu4StartAddr = NULL;

					pu4StartAddr = (uint32_t *)
							rChipConfigInfo.aucCmd;
					/* align 16 bytes because one print line
					 * is 16 bytes
					 */
					u4Length = (((u2MsgSize + 15) >> 4))
									<< 4;
					u4Line = 0;

					if (IS_ALIGN_4(
					    (unsigned long) pu4StartAddr)) {
						priv_driver_get_chip_config_4(
							pu4StartAddr, u4Length,
							u4Line, i4TotalLen,
							i4BytesWritten,
							pcCommand);
					} else {
						DBGLOG(REQ, INFO,
							"%s: rChipConfigInfo.aucCmd is not 4 bytes alignment %p\n",
							__func__,
							rChipConfigInfo.aucCmd);
					}
				}	/* ChipConfigInfo.ucRespType */
			}
		}
		/* u2MsgSize > 0 */
		DBGLOG(REQ, INFO, "%s: command result is %s\n", __func__,
		       pcCommand);
	}
	return rStatus;
}

uint32_t set_pmic_reg(struct GLUE_INFO *prGlueInfo,
				char *pcCommand, int i4TotalLen)
{
	uint32_t rStatus = WLAN_STATUS_SUCCESS;
	struct ADAPTER *prAdapter = NULL;
	uint32_t u4BufLen = 0;
	int32_t i4BytesWritten = 0;
	uint32_t u4CmdLen = 0;
	uint32_t u4PrefixLen = 0;
	struct PARAM_CUSTOM_CHIP_CONFIG_STRUCT rChipConfigInfo = {0};

	if ((!prGlueInfo) ||
	    (prGlueInfo->u4ReadyFlag == 0) ||
	    kalIsResetting()) {
		DBGLOG(REQ, WARN, "driver is not ready\n");
		return -1;
	}

	prAdapter = prGlueInfo->prAdapter;
	DBGLOG(REQ, LOUD, "command is %s\n", pcCommand);

	u4CmdLen = kalStrnLen(pcCommand, i4TotalLen);
	u4PrefixLen = kalStrLen(CMD_SET_CHIP) + 1 /* space */;

	kalMemZero(&rChipConfigInfo, sizeof(rChipConfigInfo));

	if (u4CmdLen > u4PrefixLen) {
		rChipConfigInfo.ucType = CHIP_CONFIG_TYPE_WO_RESPONSE;
		/* rChipConfigInfo.u2MsgSize = kalStrnLen(apcArgv[1],
		 *					CHIP_CONFIG_RESP_SIZE);
		 */
		rChipConfigInfo.u2MsgSize = u4CmdLen - u4PrefixLen;
		/* kalStrnCpy(rChipConfigInfo.aucCmd, apcArgv[1],
		 *	      CHIP_CONFIG_RESP_SIZE);
		 */
		kalStrnCpy(rChipConfigInfo.aucCmd, pcCommand + u4PrefixLen,
			   CHIP_CONFIG_RESP_SIZE - 1);
		rChipConfigInfo.aucCmd[CHIP_CONFIG_RESP_SIZE - 1] = '\0';


		rStatus = kalIoctl(prGlueInfo, wlanoidSetChipConfig,
				   &rChipConfigInfo, sizeof(rChipConfigInfo),
				   &u4BufLen);

		if (rStatus != WLAN_STATUS_SUCCESS) {
			DBGLOG(REQ, INFO, "%s: kalIoctl ret=%d\n", __func__,
			       rStatus);
			i4BytesWritten = -1;
		}
	}

	return rStatus;
}

uint32_t pmic_reg_off_pswvb(char *result, uint32_t clear_bit)
{
	char *token, *saveptr;
	int32_t len = 0, temp = 0;
	char last_two_bit[3];

	token = strtok_r(result, " ", &saveptr);
	if (token) {
		token = strtok_r(NULL, " ", &saveptr);
		len = kalStrLen(token);
		last_two_bit[0] = token[len - 2];
		last_two_bit[1] = token[len - 1];
		last_two_bit[2] = '\0';

		if (kalStrtoint(last_two_bit, 16, &temp) != 0)
			return 0;
		temp = temp & clear_bit;
	}
	return temp;
}

static int match_o2s_hwversion_high_level(void) {
	const char *validHwid[] = {
		"1.1.2", "1.2.0", "1.9.0",
	};
	int i;
	char *curHwversion = (char *)get_hw_version();
	for (i = 0; i < sizeof(validHwid) / sizeof(validHwid[0]); i++) {
		if (kalStrCmp(curHwversion, validHwid[i]) == 0 ) {
			return 0;
		}
	}
	return -ENOENT;
}

void pmic_bypass(struct GLUE_INFO *prGlueInfo) {
	int32_t ret = 0, reg90 = 0, reg51 = 0;
	char reg_result[GET_REG_SIZE] = {'\0'};

	if (kalStrCmp(PROJECT_O80, product_name_get()) == 0 ||
		(kalStrCmp(PROJECT_O2S, product_name_get()) == 0 &&
		(match_o2s_hwversion_high_level() == 0)) ||
		kalStrCmp(PROJECT_O81A, product_name_get()) == 0) {

		/* get mt6376 0x90 reg */
		kalStrnCpy(reg_result, GET_MT6376_REG90, sizeof(GET_MT6376_REG90) - 1);
		ret = get_pmic_reg(prGlueInfo, reg_result, IW_PRIV_GET_BUF_SIZE);

		if (ret == WLAN_STATUS_SUCCESS) {
			reg90 = pmic_reg_off_pswvb(reg_result, NORMAL_MODE_BIT);
			if (reg90 != 0) {
				kalMemSet(reg_result, 0, GET_REG_SIZE);
				kalStrnCpy(reg_result, GET_MT6376_REG51, sizeof(GET_MT6376_REG51) - 1);
				ret = get_pmic_reg(prGlueInfo, reg_result, IW_PRIV_GET_BUF_SIZE);
				reg51 = pmic_reg_off_pswvb(reg_result, UDS_MODE_BIT);

				/*set pmic MT6376 0x90 reg*/
				kalMemSet(reg_result, 0, GET_REG_SIZE);
				snprintf(reg_result, 29, "%s0x%x", SET_MT6376_REG90, reg90);
				DBGLOG(INIT, INFO, "set mt6376 pmic reg90 cmd: %s\n", reg_result);
				ret = set_pmic_reg(prGlueInfo, reg_result, IW_PRIV_GET_BUF_SIZE);

				/*set pmic MT6376 0x51 reg*/
				kalMemSet(reg_result, 0, GET_REG_SIZE);
				snprintf(reg_result, 29, "%s0x%x", SET_MT6376_REG51, reg51);
				DBGLOG(INIT, INFO, "set mt6376 pmic reg51 cmd: %s\n", reg_result);
				ret = set_pmic_reg(prGlueInfo, reg_result, IW_PRIV_GET_BUF_SIZE);

				if (ret == WLAN_STATUS_SUCCESS)
					DBGLOG(INIT, INFO, "bypass mt6376 set pmic reg success!\n");
				else
					DBGLOG(INIT, ERROR, "bypass mt6376 set pmic reg fail!\n");
			}
		} else {
			DBGLOG(INIT, ERROR, "bypass mt6376 get pmic reg fail!\n");
		}
	} else {
		DBGLOG(INIT, INFO, "deafult mt6376 pmic!\n");
	}
}
#endif

#if (CFG_XRING_EAP_IDC3 == 1)
void GetIDCConfig(struct platform_device *pdev, struct mt66xx_chip_info *chip_info)
{
	int32_t ret = 0;
	u32 value = 0;

	ret = of_property_read_u32(pdev->dev.of_node, "eap-idc3", &value);
	if (ret)
		DBGLOG(INIT, INFO, "use default disable IDC3.0\n");

	DBGLOG(INIT, INFO, "IDC config = %d\n", value);
	chip_info->eap_idc3_enable = value;
}
#endif
