// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 */

#include <linux/kernel.h>
#include <linux/string.h>
#include "connfem.h"

/*******************************************************************************
 *				M A C R O S
 ******************************************************************************/
#ifdef pr_fmt
#undef pr_fmt
#endif
#define pr_fmt(fmt) "["KBUILD_MODNAME"][TEST]" fmt


/*******************************************************************************
 *			    D A T A   T Y P E S
 ******************************************************************************/


/*******************************************************************************
 *		    F U N C T I O N   D E C L A R A T I O N S
 ******************************************************************************/


/*******************************************************************************
 *			    P U B L I C   D A T A
 ******************************************************************************/


/*******************************************************************************
 *			   P R I V A T E   D A T A
 ******************************************************************************/


/*******************************************************************************
 *			      F U N C T I O N S
 ******************************************************************************/
void connfem_test(void)
{
	struct connfem_epaelna_fem_info fem_info;
	struct connfem_epaelna_fem_info bt_fem_info;
	struct connfem_epaelna_pin_info pin_info;
	struct connfem_epaelna_laa_pin_info laa_pin_info;
	struct connfem_epaelna_flags_common cm_flags;
	struct connfem_epaelna_flags_wifi wf_flags;
	struct connfem_epaelna_flags_bt bt_flags;
	void *flags = NULL;
	int err = 0;

	memset(&fem_info, 0, sizeof(fem_info));
	memset(&bt_fem_info, 0, sizeof(bt_fem_info));
	memset(&pin_info, 0, sizeof(pin_info));
	memset(&laa_pin_info, 0, sizeof(laa_pin_info));
	memset(&cm_flags, 0, sizeof(cm_flags));
	memset(&wf_flags, 0, sizeof(wf_flags));
	memset(&bt_flags, 0, sizeof(bt_flags));

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "%s++", __func__);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_ctx %p", connfem_ctx);

	if (connfem_ctx) {
		CONNFEM_LOG(CONNFEM_LOG_INFO, "connfem_ctx->epaelna");
		cfm_epaelna_config_dump(&connfem_ctx->epaelna);
	}

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_is_available(NONE) %d",
		connfem_is_available(CONNFEM_TYPE_NONE));

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_is_available(EPAELNA) %d",
		connfem_is_available(CONNFEM_TYPE_EPAELNA));

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_is_available(NUM) %d",
		connfem_is_available(CONNFEM_TYPE_NUM));


	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_fem_info >>>");
	err = connfem_epaelna_get_fem_info(&fem_info);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_feminfo_dump(&fem_info);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_bt_fem_info >>>");
	err = connfem_epaelna_get_bt_fem_info(&bt_fem_info);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_feminfo_dump(&bt_fem_info);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_pin_info >>>");
	err = connfem_epaelna_get_pin_info(&pin_info);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_pininfo_dump(&pin_info);


	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_laa_get_pin_info >>>");
	err = connfem_epaelna_laa_get_pin_info(&laa_pin_info);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_laainfo_dump(&laa_pin_info);


	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_flags(NONE) >>>");
	err = connfem_epaelna_get_flags(CONNFEM_SUBSYS_NONE, &cm_flags);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_flags_obj_dump(CONNFEM_SUBSYS_NONE, &cm_flags);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_flags(WIFI) >>>");
	err = connfem_epaelna_get_flags(CONNFEM_SUBSYS_WIFI, &wf_flags);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_flags_obj_dump(CONNFEM_SUBSYS_WIFI, &wf_flags);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_flags(BT) >>>");
	err = connfem_epaelna_get_flags(CONNFEM_SUBSYS_BT, &bt_flags);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);
	cfm_epaelna_flags_obj_dump(CONNFEM_SUBSYS_BT, &bt_flags);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "connfem_epaelna_get_flags(NUM) >>>");
	err = connfem_epaelna_get_flags(CONNFEM_SUBSYS_NUM, flags);
	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "<<< err:%d", err);

	CONNFEM_LOG(CONNFEM_LOG_DEBUG, "%s--", __func__);
}
