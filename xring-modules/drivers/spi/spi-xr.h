/* SPDX-License-Identifier: GPL-2.0 */
#ifndef XR_SPI_HEADER_H
#define XR_SPI_HEADER_H

#include <linux/bits.h>
#include <linux/completion.h>
#include <linux/debugfs.h>
#include <linux/irqreturn.h>
#include <linux/io.h>
#include <linux/scatterlist.h>
#include <linux/spi/spi-mem.h>
#include <linux/bitfield.h>
#include <linux/pinctrl/consumer.h>
#if IS_ENABLED(CONFIG_SPI_DW_APB)
#include <dt-bindings/xring/platform-specific/dw_apb_ssi.h>
#include <dt-bindings/xring/platform-specific/spi_dma_wrap.h>
#include <dt-bindings/xring/platform-specific/spi_dma_regif.h>
#else
#include <dt-bindings/xring/platform-specific/normal_DWC_ssi_wrap.h>
#endif
#include <linux/pm_runtime.h>
#include <linux/clk.h>
#include <linux/hwspinlock.h>
#include <linux/version.h>
#if IS_ENABLED(CONFIG_XRING_DMA_PERIPHERAL)
#include <dt-bindings/xring/platform-specific/dma/xr_dma_consumer.h>
#endif

#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 12, 0))
#define spi_master_get_devdata	spi_controller_get_devdata
#define spi_master	spi_controller
#endif

#define SPI_DIV_MIN 2
#define SPI_DIV_MAX 65534

#define BUS_MAX_SPEED_HZ 50000000

#define GET_HARDWARE_TIMEOUT  1000

#define RX_BUSY		0
#define RX_BURST_LEVEL	16
#define TX_BUSY		1
#define TX_BURST_LEVEL	16

#if IS_ENABLED(CONFIG_SPI_DWC_SSI)
#define DW_SPI_CTRLR0			CTRLR0
#define DW_SPI_CTRLR1			CTRLR1
#define DW_SPI_SSIENR			SSIENR
#define DW_SPI_MWC			MWCR
#define DW_SPI_SER			SER
#define DW_SPI_BAUDR			BAUDR
#define DW_SPI_TXFTLR			TXFTLR
#define DW_SPI_RXFTLR			RXFTLR
#define DW_SPI_TXFLR			TXFLR
#define DW_SPI_RXFLR			RXFLR
#define DW_SPI_SR				SR
#define DW_SPI_IMR			IMR
#define DW_SPI_ISR			ISR
#define DW_SPI_RISR			RISR
#define DW_SPI_TXOICR			TXEICR
#define DW_SPI_RXOICR			RXOICR
#define DW_SPI_RXUICR			RXUICR
#define DW_SPI_MSTICR			MSTICR
#define DW_SPI_ICR			ICR
#define DW_SPI_DMACR			DMACR
#define DW_SPI_DMATDLR			DMATDLR
#define DW_SPI_DMARDLR			DMARDLR
#define DW_SPI_IDR			IDR
#define DW_SPI_VERSION			SSIC_VERSION_ID
#define DW_SPI_DR				DR0
#define DW_SPI_RX_SAMPLE_DLY		RX_SAMPLE_DELAY
#define DWC_SPI_CTRLR0			SPI_CTRLR0
#define DWC_SPI_AR			0x124
#define DWC_SPI_DR			0x120
#define DWC_SPI_AXIAR0			0x128
#define DWC_SPI_AXIAR1			0x12c
#define DWC_SPI_AXIAWLEN		0x50
#define DWC_SPI_AXIARLEN		0x54
#define SPI_BUF_SIZE \
	(sizeof_field(struct spi_mem_op, cmd.opcode) + \
	 sizeof_field(struct spi_mem_op, addr.val) + 256)
#endif

enum dw_ssi_type {
	SSI_MOTO_SPI = 0,
	SSI_TI_SSP,
	SSI_NS_MICROWIRE,
};

/* Slave spi_transfer/spi_mem_op related */
struct dw_spi_cfg {
	u8 tmode;
	u8 dfs;
	u32 ndf;
	u32 freq;
	bool is_dual;
};

struct dw_spi;
struct dw_spi_dma_ops {
	int (*dma_init)(struct device *dev, struct dw_spi *dws);
	void (*dma_exit)(struct dw_spi *dws);
	int (*dma_setup)(struct dw_spi *dws, struct spi_transfer *xfer);
	bool (*can_dma)(struct spi_controller *master, struct spi_device *spi,
			struct spi_transfer *xfer);
	int (*dma_transfer)(struct dw_spi *dws, struct spi_transfer *xfer);
	void (*dma_stop)(struct dw_spi *dws);
};

enum spi_pinctrl_state {
	PINCTRL_DEFAULT = 0,
	PINCTRL_SLEEP,
};

enum spi_transfer_state {
	SPI_TRANSFER_UNINITIALIZED = 0,
	SPI_TRANSFER_PREPARED,
	SPI_TRANSFER_ERR,
	SPI_TRANSFER_COMPLETE,
};

enum xr_spi_dma_type {
	XR_SPI_DMA = 1,
	DW_SPI_DMA,
};

struct dw_spi {
	struct spi_controller	*master;

	void __iomem		*regs;
	unsigned long		paddr;
	int			irq;
	u32			fifo_len;	/* depth of the FIFO buffer */
	unsigned int		dfs_offset;     /* CTRLR0 DFS field offset */
	u32			max_mem_freq;	/* max mem-ops bus freq */
	u32			max_freq;	/* max bus freq supported */

	u32			caps;		/* DW SPI capabilities */

	u32			reg_io_width;	/* DR I/O width in bytes */
	u32			bus_num;
	u16			num_cs;		/* supported slave numbers */
	void (*set_cs)(struct spi_device *spi, bool enable);

	/* Current message transfer state info */
	void			*tx;
	unsigned int		tx_len;
	void			*rx;
	unsigned int		rx_len;
	u8			buf[SPI_BUF_SIZE];
	int			dma_mapped;
	u8			n_bytes;	/* current is a 1/2 bytes op */
	irqreturn_t		(*transfer_handler)(struct dw_spi *dws);
	u32			current_freq;	/* frequency in hz */
	u32			cur_rx_sample_dly;
	u32			def_rx_sample_dly_ns;

	/* Custom memory operations */
	struct spi_controller_mem_ops mem_ops;

	/* DMA info */
	struct dma_chan		*txchan;
	u32			txburst;
	struct dma_chan		*rxchan;
	u32			rxburst;
	u32			dma_sg_burst;
	unsigned long		dma_chan_busy;
	dma_addr_t		dma_addr; /* phy address of the Data register */
	const struct dw_spi_dma_ops *dma_ops;
	struct completion	dma_completion;

#ifdef CONFIG_DEBUG_FS
	struct dentry *debugfs;
	struct debugfs_regset32 regset;
#endif
	struct device *dev;
	u32     dma_id;
	dma_addr_t   rx_dma;
	dma_addr_t   tx_dma;
	int      dma_complete_irq;
	struct hwspinlock *spi_hwspin_lock;
	spinlock_t lock;
	enum spi_transfer_state transfer_state;
	u32 hardware_lock;
	enum xr_spi_dma_type spi_dma_type;
	struct pinctrl *spi_pinctrl;
	struct pinctrl_state *pinctrl_state_default;
	struct pinctrl_state *pinctrl_state_sleep;
	u32 crg_div_min;
	u32 crg_div_max;
	bool skip_pinctrl;
	u8 mode;
	u32	wait_timeout;
	bool is_cmd_addr_invalid;
	bool always_on;
	bool pinctrl_bypass;
	int (*spi_add_host)(struct device *dev, struct dw_spi *dws);
};

struct dw_spi_mmio {
	struct dw_spi  dws;
	struct clk     *clk;
	struct clk     *pclk;
	struct clk     *aclk;
	struct clk     *clk_div;
	void           *priv;
	struct reset_control *rstc;
	struct reset_control *prstc;
};

static inline u32 dw_readl(struct dw_spi *dws, u32 offset)
{
	return __raw_readl(dws->regs + offset);
}

static inline void dw_writel(struct dw_spi *dws, u32 offset, u32 val)
{
	__raw_writel(val, dws->regs + offset);
}

static inline u32 dw_read_io_reg(struct dw_spi *dws, u32 offset)
{
	switch (dws->reg_io_width) {
	case 2:
		return readw_relaxed(dws->regs + offset);
	case 4:
	default:
		return readl_relaxed(dws->regs + offset);
	}
}

static inline void dw_write_io_reg(struct dw_spi *dws, u32 offset, u32 val)
{
	switch (dws->reg_io_width) {
	case 2:
		writew_relaxed(val, dws->regs + offset);
		break;
	case 4:
	default:
		writel_relaxed(val, dws->regs + offset);
		break;
	}
}

static inline void spi_enable_chip(struct dw_spi *dws, int enable)
{
	dw_writel(dws, DW_SPI_SSIENR, (enable ? 1 : 0));
}

/* Disable IRQ bits */
static inline void spi_mask_intr(struct dw_spi *dws, u32 mask)
{
	u32 new_mask;

	new_mask = dw_readl(dws, DW_SPI_IMR) & ~mask;
	dw_writel(dws, DW_SPI_IMR, new_mask);
}

/* Enable IRQ bits */
static inline void spi_umask_intr(struct dw_spi *dws, u32 mask)
{
	u32 new_mask;

	new_mask = dw_readl(dws, DW_SPI_IMR) | mask;
	dw_writel(dws, DW_SPI_IMR, new_mask);
}

/*
 * This disables the SPI controller, interrupts, clears the interrupts status
 * and CS, then re-enables the controller back. Transmit and receive FIFO
 * buffers are cleared when the device is disabled.
 */
static inline void spi_reset_chip(struct dw_spi *dws)
{
	spi_enable_chip(dws, 0);
	spi_mask_intr(dws, 0xff);
	dw_readl(dws, DW_SPI_ICR);
	dw_writel(dws, DW_SPI_SER, 0);
	spi_enable_chip(dws, 1);
}

static inline void spi_shutdown_chip(struct dw_spi *dws)
{
	spi_enable_chip(dws, 0);
	dw_writel(dws, DW_SPI_BAUDR, 0);
}

#if IS_ENABLED(CONFIG_SPI_DW_APB)
enum xr_dma_id {
	INTERNAL_DMA = 0,
	EXTERNAL_DMA = 3,
};
#define DW_SPI_ENDIANNESS               (1 << 25)
int xr_spi_add_host(struct device *dev, struct dw_spi *dws);
void xr_spi_dma_setup_generic(struct dw_spi *dws);
static inline void dw_spi_internal_dma_setup_generic(struct dw_spi *dws) {}
static inline int dw_spi_internal_dma_add_host(struct device *dev, struct dw_spi *dws) { return 0; }
#else
/* Bit fields in CTRLR0 */
#define SPI_DFS_OFFSET			0
#define SPI_DFS_MASK			0
#define SPI_DFS32_OFFSET		16

#define SPI_FRF_OFFSET			4
#define SPI_FRF_SPI			0x0
#define SPI_FRF_SSP			0x1
#define SPI_FRF_MICROWIRE		0x2
#define SPI_FRF_RESV			0x3

#define SPI_MODE_OFFSET			6
#define SPI_SCPH_OFFSET			6
#define SPI_SCOL_OFFSET			7

#define SPI_TMOD_OFFSET			8
#define SPI_TMOD_MASK			(0x3 << SPI_TMOD_OFFSET)
#define SPI_TMOD_TR			0x0		/* xmit & recv */
#define SPI_TMOD_TO			0x1		/* xmit only */
#define SPI_TMOD_RO			0x2		/* recv only */
#define SPI_TMOD_EPROMREAD		0x3		/* eeprom read mode */

#define SPI_SLVOE_OFFSET		10
#define SPI_SRL_OFFSET			11
#define SPI_CFS_OFFSET			12

/* Bit fields in CTRLR0 based on DWC_ssi_databook.pdf v1.01a */
#define DWC_SSI_CTRLR0_SRL_OFFSET	13
#define DWC_SSI_CTRLR0_TMOD_OFFSET	10
#define DWC_SSI_CTRLR0_TMOD_MASK	GENMASK(11, 10)
#define DWC_SSI_CTRLR0_SCPOL_OFFSET	9
#define DWC_SSI_CTRLR0_SCPH_OFFSET	8
#define DWC_SSI_CTRLR0_FRF_OFFSET	6
#define DWC_SSI_CTRLR0_DFS_OFFSET	0
#define DWC_SSI_SPI_CTRLR0_ADDR_L_OFFSET 2
#define DWC_SSI_SPI_CTRLR0_INST_L_OFFSET 8
#define DW_SSI_DMACR_ATW            3
#define DW_SSI_DMACR_INC_ENABLE     (1 << 6)
#define DWC_SSI_AXIARLEN_ARLEN__OFFSET 8
#define DWC_SSI_AXIAWLEN_AWLEN__OFFSET 8
#define CLK_STRETCH_EN (1 << 30)
#define DWC_SSI_CTRLR0_SPI_FRF_OFFSET 22
/* Bit fields in CTRLR1 */
#define SPI_NDF_MASK			GENMASK(15, 0)

/* Bit fields in SR, 7 bits */
#define SR_MASK				0x7f		/* cover 7 bits */
#define SR_BUSY				(1 << 0)
#define SR_TF_NOT_FULL			(1 << 1)
#define SR_TF_EMPT			(1 << 2)
#define SR_RF_NOT_EMPT			(1 << 3)
#define SR_RF_FULL			(1 << 4)
#define SR_TX_ERR			      (1 << 5)
#define SR_DCOL				(1 << 6)

/* Bit fields in ISR, IMR, RISR, 7 bits */
#define SPI_INT_TXEI			(1 << 0)
#define SPI_INT_TXOI			(1 << 1)
#define SPI_INT_RXUI			(1 << 2)
#define SPI_INT_RXOI			(1 << 3)
#define SPI_INT_RXFI			(1 << 4)
#define SPI_INT_MSTI			(1 << 5)
#define SPI_DMA_INT_TXUI            (1 << 7)
#define SPI_DMA_INT_AXI_ERROR       (1 << 8)
#define SPI_DMA_INT_DONE            (1 << 11)

#define SSI_INRT_MASK_EN_B		(1 << 0)

/* Bit fields in DMACR */
#define SPI_DMA_RDMAE			(1 << 0)
#define SPI_DMA_TDMAE			(1 << 1)
#define SPI_INTERNAL_DMA_ENABLE     (1 << 2)
#define CLOCK_PERIOD_COUNT          4U

#define SPI_WAIT_RETRIES		5
#define SPI_GET_BYTE(_val, _idx) \
	((_val) >> (BITS_PER_BYTE * (_idx)) & 0xff)

/* DW SPI capabilities */
#define DW_SPI_CAP_CS_OVERRIDE		BIT(0)
#define DW_SPI_CAP_KEEMBAY_MST		BIT(1)
#define DW_SPI_CAP_DWC_SSI		BIT(2)
#define DW_SPI_CAP_DFS32		BIT(3)

enum spi_frame_format {
	SPI_FORMAT__STANDARD = 0,
	SPI_FORMATL_DUAL,
	SPI_FORMATL_QUAD,
	SPI_FORMATL_OCTAL
};

void dw_spi_internal_dma_setup_generic(struct dw_spi *dws);
int dw_spi_internal_dma_add_host(struct device *dev, struct dw_spi *dws);
static inline void xr_spi_dma_setup_generic(struct dw_spi *dws) {}
static inline int xr_spi_add_host(struct device *dev, struct dw_spi *dws) { return 0; }
#endif

irqreturn_t xr_spi_dma_irq_handler(int irq, void *dev_id);
int dw_spi_runtime_resume(struct dw_spi *dws);
int dw_spi_runtime_suspend(struct dw_spi *dws);
int dw_spi_check_status(struct dw_spi *dws, bool raw);
int dw_spi_add_host(struct device *dev, struct dw_spi *dws);
#if IS_ENABLED(CONFIG_XRING_SPI)
int dw_spi_update_config(struct dw_spi *dws, struct spi_device *spi, struct dw_spi_cfg *cfg);
#endif
int dw_spi_setup(struct spi_device *spi);
void dw_spi_irq_setup(struct dw_spi *dws);
irqreturn_t dw_spi_irq(int irq, void *dev_id);
int dw_spi_prepare_transfer_hardware(struct spi_master *master);
int dw_spi_unprepare_transfer_hardware(struct spi_master *master);
void dw_spi_set_cs(struct spi_device *spi, bool enable);
void dw_spi_remove_host(struct dw_spi *dws);
void spi_hw_init(struct device *dev, struct dw_spi *dws);
void dw_spi_cleanup(struct spi_device *spi);
void dw_spi_handle_err(struct spi_controller *master,
		struct spi_message *msg);
irqreturn_t dw_spi_transfer_handler(struct dw_spi *dws);
void dw_spi_dma_setup_generic(struct dw_spi *dws);
int dw_spi_dma_wait_rx_done(struct dw_spi *dws);
int dw_spi_dma_wait_tx_done(struct dw_spi *dws, struct spi_transfer *xfer);
bool dw_spi_can_dma(struct spi_controller *master,
			   struct spi_device *spi, struct spi_transfer *xfer);
int dw_spi_dma_submit_rx(struct dw_spi *dws, struct scatterlist *sgl,
				unsigned int nents);
extern int xr_tui_resource_release(struct spi_device *spidev);
extern int xr_tui_resource_request(struct spi_device *spidev);
#endif /* XR_SPI_HEADER_H */
