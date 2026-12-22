/* SPDX-License-Identifier: GPL-2.0-or-later */
/**
 * Copyright (c) 2023 Code Construct
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */
#ifndef __XRING_I3C_H__
#define __XRING_I3C_H__

#include <linux/clk.h>
#include <linux/i3c/master.h>
#include <linux/reset.h>
#include <linux/types.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/scatterlist.h>
#include <linux/pinctrl/consumer.h>
#include <linux/hwspinlock.h>

#include <dt-bindings/xring/platform-specific/DWC_mipi_i3c_header.h>

#if IS_ENABLED(CONFIG_XRING_I3C_V2)
#include <dt-bindings/xring/platform-specific/lms_crg.h>
#include <dt-bindings/xring/platform-specific/peri_crg.h>
#include <dt-bindings/xring/platform-specific/dma/xr_dma_consumer.h>

#define RX_TX_DATA_PORT			XFER_DATA_PORT
#else
#define DEVICE_CTRL			DWC_MIPI_I3C_DEVICE_CTRL
#define DEVICE_ADDR			DWC_MIPI_I3C_DEVICE_ADDR
#define HW_CAPABILITY			DWC_MIPI_I3C_HW_CAPABILITY
#define COMMAND_QUEUE_PORT		DWC_MIPI_I3C_COMMAND_QUEUE_PORT
#define RESPONSE_QUEUE_PORT		DWC_MIPI_I3C_RESPONSE_QUEUE_PORT
#define RX_TX_DATA_PORT			DWC_MIPI_I3C_RX_DATA_PORT  /* DWC_MIPI_I3C_TX_DATA_PORT */
#define IBI_QUEUE_STATUS		DWC_MIPI_I3C_IBI_QUEUE_STATUS
#define QUEUE_THLD_CTRL			DWC_MIPI_I3C_QUEUE_THLD_CTRL
#define DATA_BUFFER_THLD_CTRL		DWC_MIPI_I3C_DATA_BUFFER_THLD_CTRL
#define IBI_QUEUE_CTRL			DWC_MIPI_I3C_IBI_QUEUE_CTRL
#define IBI_MR_REQ_REJECT		0x2C
#define IBI_SIR_REQ_REJECT		0x30
#define RESET_CTRL			DWC_MIPI_I3C_RESET_CTRL
#define SLV_EVENT_CTRL			0x38
#define INTR_STATUS			DWC_MIPI_I3C_INTR_STATUS
#define INTR_STATUS_EN			DWC_MIPI_I3C_INTR_STATUS_EN
#define INTR_SIGNAL_EN			DWC_MIPI_I3C_INTR_SIGNAL_EN
#define INTR_FORCE			DWC_MIPI_I3C_INTR_FORCE
#define QUEUE_STATUS_LEVEL		DWC_MIPI_I3C_QUEUE_STATUS_LEVEL
#define DATA_BUFFER_STATUS_LEVEL	DWC_MIPI_I3C_DATA_BUFFER_STATUS_LEVEL
#define PRESENT_STATE			DWC_MIPI_I3C_PRESENT_STATE
#define CCC_DEVICE_STATUS		0x58
#define DEVICE_ADDR_TABLE_POINTER	DWC_MIPI_I3C_DEVICE_ADDR_TABLE_POINTER
#define DEV_CHAR_TABLE_POINTER		DWC_MIPI_I3C_DEV_CHAR_TABLE_POINTER
#define VENDOR_SPECIFIC_REG_POINTER	DWC_MIPI_I3C_VENDOR_SPECIFIC_REG_POINTER
#define SLV_PID_VALUE			0x74
#define SLV_CHAR_CTRL			0x78
#define SLV_MAX_LEN			0x7c
#define MAX_READ_TURNAROUND		0x80
#define MAX_DATA_SPEED			0x84
#define SLV_DEBUG_STATUS		0x88
#define SLV_INTR_REQ			0x8c
#define DEVICE_CTRL_EXTENDED		DWC_MIPI_I3C_DEVICE_CTRL_EXTENDED
#define SCL_I3C_OD_TIMING		DWC_MIPI_I3C_SCL_I3C_OD_TIMING
#define SCL_I3C_PP_TIMING		DWC_MIPI_I3C_SCL_I3C_PP_TIMING
#define SCL_I2C_FM_TIMING		DWC_MIPI_I3C_SCL_I2C_FM_TIMING
#define SCL_I2C_FMP_TIMING		DWC_MIPI_I3C_SCL_I2C_FMP_TIMING
#define SCL_EXT_LCNT_TIMING		DWC_MIPI_I3C_SCL_EXT_LCNT_TIMING
#define SCL_EXT_TERMN_LCNT_TIMING	DWC_MIPI_I3C_SCL_EXT_TERMN_LCNT_TIMING
#define BUS_FREE_TIMING			0xd4
#define BUS_IDLE_TIMING			0xd8
#define I3C_VER_ID			DWC_MIPI_I3C_I3C_VER_ID
#define I3C_VER_TYPE			DWC_MIPI_I3C_I3C_VER_TYPE
#define EXTENDED_CAPABILITY		0xe8
#define SLAVE_CONFIG			0xec
#define QUEUE_SIZE_CAPABILITY		DWC_MIPI_I3C_QUEUE_SIZE_CAPABILITY
#endif

#ifdef pr_fmt
#undef pr_fmt
#endif
#define pr_fmt(fmt)		"XR_I3C[%s:%d]: " fmt, __func__, __LINE__

#define I3C_DEBUG_BUF_SIZE	16

#define NBYTE			4
#define NBYTE_MASK		3
#define NRX_WORDS_DIV_BASE	4

#define DEQUEUE_XFER_DELAY_10US	10	/* 10us */
#define DEQUEUE_XFER_TIMEOUT	1000000	/* 1000000us */

#define XR_IBI_DATA_THLD	QUEUE_THLD_CTRL_IBI_DATA(31)
#define XR_IBI_STATUS_THLD	QUEUE_THLD_CTRL_IBI_STAT(1)

#define EVEN_PARITY_VAL		0x9669

#define XR_I3C_IRQ_EXIT		0x0
#define XR_I3C_IRQ_RUNING	0x1
#define XR_I3C_RECOVERING	0x2
#define XR_I3C_TRANS_DONE	0x3

#define XR_I3C_SR_RESUME	0x0
#define XR_I3C_SR_SUSPEND	0x1

#define I3C_CLK_PREPARE_ENABLE		1
#define I3C_CLK_DISABLE_UNPREPARE	2
#define I3C_CLK_ENABLE			3
#define I3C_CLK_DISABLE			4

#define PINCTRL_CONFIG_ERROR	-EIO
#define PINCTRL_ALREADY_INIT	1

#define I3C_SR_WAIT_XFER_TIMEOUT	100  /* 100ms */
#define GET_HARDWARE_LOCK_TIMEOUT	1000  /* 1s */

#define DW_I3C_MAX_DEVS 32

/* DEVICE_CTRL */
#define DEV_CTRL_ENABLE			BIT(31)
#define DEV_CTRL_RESUME			BIT(30)
#define DEV_DMA_ENABLE			BIT(28)
#define DEV_CTRL_HOT_JOIN_NACK		BIT(8)
#define DEV_CTRL_I2C_SLAVE_PRESENT	BIT(7)
#define DEV_CTRL_IBA_INCLUDE		BIT(0)

/* DEVICE_ADDR */
#define DEV_ADDR_DYNAMIC_ADDR_VALID	BIT(31)
#define DEV_ADDR_DYNAMIC(x)		(((x) << 16) & GENMASK(22, 16))

/* COMMAND_QUEUE_PORT */
#define COMMAND_PORT_TOC		BIT(30)
#define COMMAND_PORT_READ_TRANSFER	BIT(28)
#define COMMAND_PORT_SDAP		BIT(27)
#define COMMAND_PORT_ROC		BIT(26)
#define COMMAND_PORT_SPEED(x)		(((x) << 21) & GENMASK(23, 21))
#define COMMAND_PORT_DEV_INDEX(x)	(((x) << 16) & GENMASK(20, 16))
#define COMMAND_PORT_CP			BIT(15)
#define COMMAND_PORT_CMD(x)		(((x) << 7) & GENMASK(14, 7))
#define COMMAND_PORT_TID(x)		(((x) << 3) & GENMASK(6, 3))

#define COMMAND_PORT_ARG_DATA_LEN(x)	(((u32)((x) << 16) & GENMASK(31, 16)) & 0xFFFFFFFF)
#define COMMAND_PORT_ARG_DATA_LEN_MAX	65536
#define COMMAND_PORT_TRANSFER_ARG	0x01

#define COMMAND_PORT_SDA_DATA_BYTE_3(x)	(((x) << 24) & GENMASK(31, 24))
#define COMMAND_PORT_SDA_DATA_BYTE_2(x)	(((x) << 16) & GENMASK(23, 16))
#define COMMAND_PORT_SDA_DATA_BYTE_1(x)	(((x) << 8) & GENMASK(15, 8))
#define COMMAND_PORT_SDA_BYTE_STRB_3	BIT(5)
#define COMMAND_PORT_SDA_BYTE_STRB_2	BIT(4)
#define COMMAND_PORT_SDA_BYTE_STRB_1	BIT(3)
#define COMMAND_PORT_SHORT_DATA_ARG	0x02

#define COMMAND_PORT_DEV_COUNT(x)	(((x) << 21) & GENMASK(25, 21))
#define COMMAND_PORT_ADDR_ASSGN_CMD	0x03

/* RESPONSE_QUEUE_PORT */
#define RESPONSE_PORT_ERR_STATUS(x)	(((x) & GENMASK(31, 28)) >> 28)
#define RESPONSE_NO_ERROR		0
#define RESPONSE_ERROR_CRC		1
#define RESPONSE_ERROR_PARITY		2
#define RESPONSE_ERROR_FRAME		3
#define RESPONSE_ERROR_IBA_NACK		4
#define RESPONSE_ERROR_ADDRESS_NACK	5
#define RESPONSE_ERROR_OVER_UNDER_FLOW	6
#define RESPONSE_ERROR_TRANSF_ABORT	8
#define RESPONSE_ERROR_I2C_W_NACK_ERR	9
#define RESPONSE_PORT_TID(x)		(((x) & GENMASK(27, 24)) >> 24)
#define RESPONSE_PORT_DATA_LEN(x)	((x) & GENMASK(15, 0))

/* QUEUE_THLD_CTRL */
#define QUEUE_THLD_CTRL_IBI_STAT_MASK	GENMASK(31, 24)
#define QUEUE_THLD_CTRL_IBI_STAT(x)	(((x) - 1) << 24)
#define QUEUE_THLD_CTRL_IBI_DATA_MASK	GENMASK(20, 16)
#define QUEUE_THLD_CTRL_IBI_DATA(x)	((x) << 16)
#define QUEUE_THLD_CTRL_RESP_BUF_MASK	GENMASK(15, 8)
#define QUEUE_THLD_CTRL_RESP_BUF(x)	(((x) - 1) << 8)
#define CMD_EMPTY_BUF_THLD_MASK		GENMASK(7, 0)
#define CMD_EMPTY_BUF_THLD(x)		(((x) - 1) << 0)

/* DATA_BUFFER_THLD_CTRL */
#define DATA_BUFFER_THLD_CTRL_RX_BUF	GENMASK(11, 8)

/* RESET_CTRL */
#define RESET_CTRL_IBI_QUEUE		BIT(5)
#define RESET_CTRL_RX_FIFO		BIT(4)
#define RESET_CTRL_TX_FIFO		BIT(3)
#define RESET_CTRL_RESP_QUEUE		BIT(2)
#define RESET_CTRL_CMD_QUEUE		BIT(1)
#define RESET_CTRL_SOFT			BIT(0)

/* INTR_STATUS */
/* INTR_STATUS_EN */
/* INTR_SIGNAL_EN */
/* INTR_FORCE */
#define INTR_BUSOWNER_UPDATE_STAT	BIT(13)
#define INTR_IBI_UPDATED_STAT		BIT(12)
#define INTR_READ_REQ_RECV_STAT		BIT(11)
#define INTR_DEFSLV_STAT		BIT(10)
#define INTR_TRANSFER_ERR_STAT		BIT(9)
#define INTR_DYN_ADDR_ASSGN_STAT	BIT(8)
#define INTR_CCC_UPDATED_STAT		BIT(6)
#define INTR_TRANSFER_ABORT_STAT	BIT(5)
#define INTR_RESP_READY_STAT		BIT(4)
#define INTR_CMD_QUEUE_READY_STAT	BIT(3)
#define INTR_IBI_THLD_STAT		BIT(2)
#define INTR_RX_THLD_STAT		BIT(1)
#define INTR_TX_THLD_STAT		BIT(0)
#define INTR_ALL			(INTR_BUSOWNER_UPDATE_STAT |	\
					INTR_IBI_UPDATED_STAT |		\
					INTR_READ_REQ_RECV_STAT |	\
					INTR_DEFSLV_STAT |		\
					INTR_TRANSFER_ERR_STAT |	\
					INTR_DYN_ADDR_ASSGN_STAT |	\
					INTR_CCC_UPDATED_STAT |		\
					INTR_TRANSFER_ABORT_STAT |	\
					INTR_RESP_READY_STAT |		\
					INTR_CMD_QUEUE_READY_STAT |	\
					INTR_IBI_THLD_STAT |		\
					INTR_TX_THLD_STAT |		\
					INTR_RX_THLD_STAT)

#define INTR_MASTER_MASK		(INTR_TRANSFER_ERR_STAT |	\
					 INTR_RESP_READY_STAT)

#define QUEUE_STATUS_IBI_STATUS_CNT(x)	(((x) & GENMASK(28, 24)) >> 24)
#define QUEUE_STATUS_IBI_BUF_BLR(x)	(((x) & GENMASK(23, 16)) >> 16)
#define QUEUE_STATUS_LEVEL_RESP(x)	(((x) & GENMASK(15, 8)) >> 8)
#define QUEUE_STATUS_LEVEL_CMD(x)	((x) & GENMASK(7, 0))

/* DATA_BUFFER_STATUS_LEVEL */
#define DATA_BUFFER_STATUS_LEVEL_TX(x)	((x) & GENMASK(7, 0))
#define RX_BUF_BLR(x)			((x) & GENMASK(31, 16))

/* DEVICE_ADDR_TABLE_POINTER */
#define DEV_ADDR_TABLE_DEPTH_OFFSET	16
#define DEVICE_ADDR_TABLE_DEPTH(x)	(((x) & GENMASK(31, 16)) >> 16)
#define DEVICE_ADDR_TABLE_ADDR(x)	((x) & GENMASK(7, 0))

/* DEVICE_CTRL_EXTENDED */
/* SCL_I3C_OD_TIMING */
/* SCL_I3C_PP_TIMING */
#define SCL_I3C_TIMING_HCNT(x)		(((x) << 16) & GENMASK(23, 16))
#define SCL_I3C_TIMING_LCNT(x)		((x) & GENMASK(7, 0))
#define SCL_I3C_TIMING_CNT_MIN		5

/* SCL_I2C_FM_TIMING */
#define SCL_I2C_FM_TIMING_HCNT(x)	(((x) << 16) & GENMASK(31, 16))
#define SCL_I2C_FM_TIMING_LCNT(x)	((x) & GENMASK(15, 0))

/* SCL_I2C_FMP_TIMING */
#define SCL_I2C_FMP_TIMING_HCNT(x)	(((x) << 16) & GENMASK(23, 16))
#define SCL_I2C_FMP_TIMING_LCNT(x)	((x) & GENMASK(15, 0))

/* SCL_EXT_LCNT_TIMING */
#define SCL_EXT_LCNT_4(x)		(((x) << 24) & GENMASK(31, 24))
#define SCL_EXT_LCNT_3(x)		(((x) << 16) & GENMASK(23, 16))
#define SCL_EXT_LCNT_2(x)		(((x) << 8) & GENMASK(15, 8))
#define SCL_EXT_LCNT_1(x)		((x) & GENMASK(7, 0))

/* SCL_EXT_TERMN_LCNT_TIMING */
#define BUS_FREE_TIMING			0xd4
#define BUS_I3C_MST_FREE(x)		((x) & GENMASK(15, 0))

#define BUS_IDLE_TIMING			0xd8
#define EXTENDED_CAPABILITY		0xe8
#define SLAVE_CONFIG			0xec

#define DEV_ADDR_TABLE_IBI_MDB		BIT(12)
#define DEV_ADDR_TABLE_SIR_REJECT	BIT(13)
#define DEV_ADDR_TABLE_LEGACY_I2C_DEV	BIT(31)
#define DEV_ADDR_TABLE_DYNAMIC_ADDR(x)	(((x) << 16) & GENMASK(23, 16))
#define DEV_ADDR_TABLE_STATIC_ADDR(x)	((x) & GENMASK(6, 0))
#define DEV_ADDR_TABLE_LOC(start, idx)	((start) + ((idx) << 2))

#define I3C_BUS_SDR1_SCL_RATE		8000000
#define I3C_BUS_SDR2_SCL_RATE		6000000
#define I3C_BUS_SDR3_SCL_RATE		4000000
#define I3C_BUS_SDR4_SCL_RATE		2000000
#define I3C_BUS_I2C_FM_TLOW_MIN_NS	1300
#define I3C_BUS_I2C_FMP_TLOW_MIN_NS	500
#define I3C_BUS_THIGH_MAX_NS		41

#define XFER_TIMEOUT (msecs_to_jiffies(10000))

struct dw_i3c_cmd {
	u32 cmd_lo;
	u32 cmd_hi;
	u16 tx_len;
	const void *tx_buf;
	u16 rx_len;
	void *rx_buf;
	u8 error;
};

struct dw_i3c_xfer {
	struct list_head node;
	struct completion comp;
	int ret;
	unsigned int ncmds;
	struct dw_i3c_cmd cmds[];
};

struct dw_i3c_i2c_dev_data {
	u8 index;
	struct i3c_generic_ibi_pool *ibi_pool;
};

struct dw_i3c_master_caps {
	u8 cmdfifodepth;
	u8 datafifodepth;
};

struct dw_i3c_dat_entry {
	u8 addr;
	bool is_i2c_addr;
	struct i3c_dev_desc *ibi_dev;
};

#define DMA_BIT_MASK_64		64
#define DMA_BIT_MASK_32		32
#define DMA_THRESHOLD_LEVEL	8
#define DMA_CMD_THRESHOLD	8
#define DMA_RESP_THRESHOLD	DMA_CMD_THRESHOLD

#define DMA_CMD_BUF_DEF_SIZE	64
#define DMA_RESP_BUF_DEF_SIZE	32

#define I3C_TX_DMA_NAME		"tx"
#define I3C_RX_DMA_NAME		"rx"
#define I3C_CMD_DMA_NAME	"cmd"
#define I3C_RESP_DMA_NAME	"resp"

/* CMD: hi-low */
#define XR_DMA_I3C_CMD_NUM(x)		((x) * 2)
#define XR_DMA_I3C_CMD_HI(x)		((x) * 2)
#define XR_DMA_I3C_CMD_LO(x)		(((x) * 2) + 1)
#define CMD_TO_WORD_BYTES(x)		((x) * 4)
#define RESP_TO_WORD_BYTES(x)		((x) * 4)

#define I3C_WORD_PRE_BYTES		4
#define I3C_MSG_MAX_MSGS		8

#define I3C_FIFO_WORD_TO_BYTES(x)	((x) * I3C_WORD_PRE_BYTES)
#define I3C_DMA_TX_REQ_THLD		(0x3 << 0)
#define I3C_DMA_RX_REQ_THLD		(0x3 << 8)
#define I3C_DMA_TX_START_THLD		(0x0 << 16)
#define I3C_DMA_RX_START_THLD		(0x0 << 24)

struct dma_rx_msgs {
	u16			index;
	u8			*buf;
	u16			len;
};

struct xr_external_dma {
	struct dma_chan		*tx_chan;
	struct dma_chan		*rx_chan;
	struct dma_chan		*cmd_chan;
	struct dma_chan		*resp_chan;

	struct scatterlist	tx_sg[I3C_MSG_MAX_MSGS];
	struct scatterlist	rx_sg[I3C_MSG_MAX_MSGS];

	u8			tx_msg_idx;
	u8			rx_msg_idx;
	u8			cmd_msg_idx;
	u8			resp_msg_idx;

	dma_addr_t		tx_dma_buf_phy;
	dma_addr_t		rx_dma_buf_phy;
	dma_addr_t		cmd_dma_buf_phy;
	dma_addr_t		resp_dma_buf_phy;

	u16			tx_len; /* 4 bytes word, round up */
	u8			*tx_buf;
	u16			rx_len;
	u8			*rx_buf;
	u16			cmd_len;
	u32			*cmd_buf;
	u16			resp_len;
	u32			*resp_buf;

	u32			cmd_buf_def[DMA_CMD_BUF_DEF_SIZE];
	u32			resp_buf_def[DMA_RESP_BUF_DEF_SIZE];

	struct dma_rx_msgs	tx_msgs[I3C_MSG_MAX_MSGS];
	struct dma_rx_msgs	rx_msgs[I3C_MSG_MAX_MSGS];

	struct dma_slave_config	tx_config;
	struct dma_slave_config	rx_config;
	struct dma_slave_config	cmd_config;
	struct dma_slave_config	resp_config;

#if IS_ENABLED(CONFIG_XRING_I3C_V2)
	struct xr_dma_peripheral_config tx_peri_cfg;
	struct xr_dma_peripheral_config rx_peri_cfg;
#endif
	struct dma_async_tx_descriptor	*rx_desc;
	struct dma_async_tx_descriptor	*tx_desc;
	struct dma_async_tx_descriptor	*cmd_desc;
	struct dma_async_tx_descriptor	*resp_desc;

	dma_cookie_t		rx_cookie;
	dma_cookie_t		tx_cookie;
	dma_cookie_t		cmd_cookie;
	dma_cookie_t		resp_cookie;

	bool			using_rx_dma;
	bool			using_tx_dma;
	bool			using_cmd_dma;
	bool			using_resp_dma;

	struct completion	dma_complete;

	bool			cmd_support_dma;
	bool			resp_support_dma;

	atomic_t		complete_cnt;
	int			used_dma_cnt;
};

struct dw_i3c_master {
	struct device			*dev;
	struct i3c_master_controller	base;
	u16				maxdevs;
	u16				datstartaddr;
	u32				free_pos;
	u8				master_dyn_addr;
	atomic_t			i3c_sr_sta;
	int				i3c_status;
	int				irq;
	spinlock_t			irq_running_lock;
	int				pinctrl_flag;
	struct pinctrl			*pinctrl;
	bool				share_pinctrl;
	struct gpio_desc		*scl_gpiod;
	struct gpio_desc		*sda_gpiod;
	struct mutex			xfer_lock;
	unsigned int			hw_spinlock_id;
	struct hwspinlock		*hwspin_lock;
	struct {
		struct list_head	list;
		struct dw_i3c_xfer	*cur;
		spinlock_t		lock;
	} xferqueue;
	struct dw_i3c_master_caps	caps;
	void __iomem			*regs;
	resource_size_t			ip_paddr;
	dma_addr_t			data_fifo_addr;
	dma_addr_t			cmd_fifo_addr;
	dma_addr_t			resp_fifo_addr;
	struct reset_control		*core_rst;
	struct reset_control		*prst;
	struct clk			*core_clk;
	struct clk			*pclk;
	u32				sir_rej_mask;
	bool				i2c_slv_prsnt;
	u32				dev_addr;
	u32				i3c_pp_timing;
	u32				i3c_od_timing;
	u32				ext_lcnt_timing;
	u32				bus_free_timing;
	u32				i2c_fm_timing;
	u32				i2c_fmp_timing;
	u32				clk_cnt;
	u32				rst_cnt;
	int				i3c_bus_id;

	/**
	 * Per-device hardware data, used to manage the device address table (DAT)
	 */
	struct dw_i3c_dat_entry		devs[DW_I3C_MAX_DEVS];
	spinlock_t devs_lock;

	struct xr_external_dma		*external_dma;
	bool				support_dma;
	struct dentry			*xr_i3c_dentry;
	bool				only_i2c;
};

int xr_i3c_dma_init(struct dw_i3c_master *master);
int dw_i3c_common_test(struct dw_i3c_master *master);

int xr_i3c_dma_xfers(struct i3c_dev_desc *dev,
	struct i3c_priv_xfer *i3c_xfers, int i3c_nxfers);
void xr_i3c_release_dma(struct dw_i3c_master *master);
int i3c_dma_unmap(struct dw_i3c_master *master);
int terminate_dma_transfer(struct dw_i3c_master *master);
int i3c_dma_irq_handler(struct dw_i3c_master *master);

void dw_i3c_master_disable(struct dw_i3c_master *master);
void dw_i3c_master_enable(struct dw_i3c_master *master);
int i3c_runtime_resume(struct device *dev);
int i3c_runtime_suspend(struct device *dev);
int xr_i3c_suspend(struct device *dev);
int xr_i3c_resume(struct device *dev);
int i3c_irq_lock(struct dw_i3c_master *master, u32 state);
int i3c_pinsctrl(struct dw_i3c_master *master, const char *name);
int i3c_prepare_clk(struct dw_i3c_master *master, u8 flag);
int dw_i3c_clk_cfg(struct dw_i3c_master *master);
int dw_i2c_clk_cfg(struct dw_i3c_master *master);
int dw_i3c_master_daa(struct i3c_master_controller *m);
int xr_i3c_debugfs_init(struct dw_i3c_master *master);
void xr_i3c_cleanup_debugfs(struct dw_i3c_master *master);
int i3c_init_recovery_info(struct dw_i3c_master *master);
int i3c_generic_scl_recovery(struct dw_i3c_master *master);
int i3c_bus_recovery(struct dw_i3c_master *master);
void dw_i3c_master_set_intr_regs(struct dw_i3c_master *master);
int i3c_hardware_spinlock(struct dw_i3c_master *master);
int i3c_deassert_rst(struct dw_i3c_master *master, bool deassert);

int dw_i3c_common_probe(struct dw_i3c_master *master,
			struct platform_device *pdev);
void dw_i3c_common_remove(struct dw_i3c_master *master);

int i3c_reg_show(struct seq_file *s, void *p);

#endif
