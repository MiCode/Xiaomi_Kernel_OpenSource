/*
 * adv4101_reset_api.h - API declarations for adv4101 SPI1 reset and P2 entry delay
 *
 * Copyright (c) 2025 Analog Devices Inc.
 */

#ifndef ADV4101_RESET_API_H
#define ADV4101_RESET_API_H

#include <linux/types.h>

/**
 * adv4101_spi1_reset - Triggers a soft reset of SPI1 on ADV4101
 *
 * Returns: 0 on success, negative errno on failure
 */
int adv4101_spi1_reset(void);

/**
 * adv4101_full_reset - Queues a full reset of ADV4101 via workqueue
 *
 * Returns: 0 on success, -EALREADY if already pending, negative errno on failure
 */
int adv4101_full_reset(void);

/**
 * adv4101_p2_entry_delay - Controls P2->P0/P1 entry delay for TP SPI operation
 * @use_long: true for long delay (40ms), false for short delay (2ms)
 *
 * Modifies registers 0x0030/0x0031 (ENT_P0GPIO_CNT0/1) and
 * 0x0032/0x0033 (ENT_P1_CNT0/1) on the local device.
 *
 * Returns: 0 on success, negative errno on failure
 */
int adv4101_p2_entry_delay(bool use_long);

/**
 * adv4101_register_tp_spi_enable_cb - Register a callback for SPI enable/disable
 * @cb: function pointer of the form int (*)(bool enable), or NULL to unregister
 */
void adv4101_register_tp_spi_enable_cb(int (*cb)(bool enable));

#endif /* ADV4101_RESET_API_H */
