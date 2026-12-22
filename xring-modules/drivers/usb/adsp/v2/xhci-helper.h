/* SPDX-License-Identifier: GPL-2.0 */
/*
 * xhci-helper.h - xHCI helper functions for Proxy HCD Driver.
 *
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 */

#ifndef _XR_USB_ADSP_XHCI_HELPER_H
#define _XR_USB_ADSP_XHCI_HELPER_H

#include <linux/version.h>
#if IS_ENABLED(CONFIG_XRING_USB_XHCI_HCD)
#if KERNEL_VERSION(6, 18, 0) > LINUX_VERSION_CODE
#include "../../gki-usb-612/host/xhci.h"
#include "../../gki-usb-612/host/xring-xhci-sideband.h"
#else
#include "../../gki-usb-618/host/xhci.h"
#include "../../gki-usb-618/host/xring-xhci-sideband.h"
#endif
#else
#include <host/xhci.h>
#include <linux/usb/xhci-sideband.h>
#endif

#define	PORT_WAKE_BITS	(PORT_WKOC_E | PORT_WKDISC_E | PORT_WKCONN_E)
#define	PORT_RWC_BITS	(PORT_CSC | PORT_PEC | PORT_WRC | PORT_OCC | \
			 PORT_RC | PORT_PLC | PORT_PE)
#define XHCI_EHB BIT(3)
#define XHCI_USB2_PORT 0
#define USB_ADSP_AUTOSUSPEND_DELAY 5000

static inline bool xhci_trb_is_link(union xhci_trb *trb)
{
	return TRB_TYPE_LINK_LE32(trb->link.control);
}

static inline bool xhci_last_trb_on_seg(struct xhci_segment *seg,
					union xhci_trb *trb)
{
	return trb == &seg->trbs[TRBS_PER_SEGMENT - 1];
}

static inline bool xhci_last_trb_on_ring(struct xhci_ring *ring,
					 struct xhci_segment *seg,
					 union xhci_trb *trb)
{
	return xhci_last_trb_on_seg(seg, trb) && (seg->next == ring->first_seg);
}

static inline void xhci_inc_td_cnt(struct urb *urb)
{
	struct urb_priv *urb_priv = urb->hcpriv;

	urb_priv->num_tds_done++;
}

static inline bool xhci_last_td_in_urb(struct xhci_td *td)
{
	struct urb_priv *urb_priv = td->urb->hcpriv;

	return urb_priv->num_tds_done == urb_priv->num_tds;
}

static inline struct xhci_ring *
usb_adsp_get_xhci_evt_ring(struct xhci_hcd *xhci)
{
	if (xhci->max_interrupters == 0 || !xhci->interrupters)
		return NULL;

	if (!xhci->interrupters[0])
		return NULL;

	return xhci->interrupters[0]->event_ring;
}

static inline struct xhci_intr_reg __iomem *
usb_adsp_get_xhci_ir_set(struct xhci_hcd *xhci)
{
	if (xhci->max_interrupters == 0 || !xhci->interrupters)
		return NULL;

	if (!xhci->interrupters[0])
		return NULL;

	return xhci->interrupters[0]->ir_set;
}

static inline struct xhci_ring *
usb_adsp_get_xhci_sideband_evt_ring(struct xhci_sideband *sb)
{
	if (!sb || !sb->ir)
		return NULL;

	return sb->ir->event_ring;
}

static inline struct xhci_intr_reg __iomem *
usb_adsp_get_xhci_sideband_ir_set(struct xhci_sideband *sb)
{
	if (!sb || !sb->ir)
		return NULL;

	return sb->ir->ir_set;
}

struct xhci_virt_device *usb_adsp_get_xhci_dev(struct xhci_hcd *xhci,
					       int slot_id);
void xhci_inc_deq(struct xhci_hcd *xhci, struct xhci_ring *ring);
struct xhci_segment *xhci_trb_in_td(struct xhci_hcd *xhci,
				    struct xhci_segment *start_seg,
				    union xhci_trb *start_trb,
				    union xhci_trb *end_trb,
				    dma_addr_t suspect_dma);
int xhci_td_cleanup(struct xhci_hcd *xhci, struct xhci_td *td,
		    struct xhci_ring *ep_ring, int status);
void usb_adsp_xhci_hc_died(struct xhci_hcd *xhci);
void xhci_quiesce(struct xhci_hcd *xhci);

#endif /* _XR_USB_ADSP_XHCI_HELPER_H */
