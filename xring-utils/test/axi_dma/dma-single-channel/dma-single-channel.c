// SPDX-License-Identifier:  GPL-2.0
/**
 * Single channel transmission
 */
#include <linux/bug.h>
#include <linux/init.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/slab.h>
#include <linux/dmaengine.h>
#include <linux/dma-mapping.h>
#include <linux/printk.h>
#include <linux/moduleparam.h>
#include <linux/types.h>
#include <linux/string.h>
#include <linux/miscdevice.h>
#include <linux/fs.h>
#include <asm/uaccess.h>
#include <linux/uaccess.h>
#include <linux/delay.h>
#include <linux/errno.h>
#include <linux/gfp.h>

#define DMA_BLOCK_SIZE	(262144)  /* Block size is 256KB */
#define WIDTH_BYTE		(4)  /* 32 bit */
#define LLI_NUM			(4)
#define TRANS_SIZE		(DMA_BLOCK_SIZE * WIDTH_BYTE * LLI_NUM)  /* block=262144, width=32bit->4byte, LLI = 4 */
#define CHANNEL_NUM		(3)  /* test channel number */

#define DMA_ERROR		(-1)
#define DMA_SUCCESS		(0)
#define SRC_CHAR		('0')
#define DST_CHAR		(0x55)
#define DEFAULT_STEP	(-1)

struct dma_chan *dma_test_chan = NULL;  /* alloc DMA Channel */
dma_addr_t src_phys;  /* Source physical address */
dma_addr_t dst_phys;  /* Destination physical address */
void *src11;  /* Source virtual address */
void *dst11;  /* Destination virtual address */
static int dma_test_status = DMA_ERROR;  /* test status */
int n = DEFAULT_STEP;  /* Module parameters used to specify the step size for printing test data */
module_param(n, int, S_IRUGO | S_IWUSR);

/**
 * Prints characters at the specified step size
 * @start: start address
 * @end: end address
 * @step: step size
 */
void show_result(__u64 start, __u64 end, __u64 step)
{
	int i;
	for (i = start; i < end; i += step) {
		printk("src11[%d]:%c   dst11[%d]:%c\n",
					i, *(((char *)src11) + i),
					i, *(((char *)dst11) + i));
	}
}

void dma_complete_check(void *dma_async_param)
{
	int ret = 0;
	dma_test_status = DMA_SUCCESS;

	ret = memcmp(src11, dst11, TRANS_SIZE);
	if (ret == 0)
		printk("COPY OK ---- memcmp ---- %d\n", ret);
	else
		printk("COPY ERROR ---- memcmp ---- %d\n", ret);
}

static int axi_dma_test_1(void)
{
	struct dma_async_tx_descriptor *desc_tx = NULL;
	dma_cookie_t cookie;
	int i;
	char c;

	dma_cap_mask_t mask;
	dma_cap_zero(mask);
	dma_cap_set(DMA_MEMCPY, mask);

	/* request channel */
	dma_test_chan = dma_request_channel(mask, 0, NULL);
	pr_info("--- dma_request_channel ---- chan: %lx -- %s\n", dma_test_chan, dma_chan_name(dma_test_chan));
	if (!dma_test_chan)
		return -1;

	pr_info("--- dma_request_channel is OK !\n");

	/* coherent memory */
	src11 = dma_alloc_coherent(dma_test_chan->device->dev, TRANS_SIZE, &src_phys, GFP_KERNEL | GFP_DMA);
	if (NULL == src11) {
		printk("can't alloc buffer for src\n");
		return -ENOMEM;
	}
	pr_info("--- src_phys:%lx    src11:%lx\n", src_phys, src11);

	dst11 = dma_alloc_coherent(dma_test_chan->device->dev, TRANS_SIZE, &dst_phys, GFP_KERNEL | GFP_DMA);
	if (NULL == dst11) {
		printk("can't alloc buffer for dst\n");
		return -ENOMEM;
	}
	pr_info("--- dst_phys:%lx    dst11:%lx\n", dst_phys, dst11);

	c = SRC_CHAR;
	/* block size: 262144 */
	for (i = 0; i < TRANS_SIZE; i++) {
		*(((char *)src11) + i) = c;
		if ((i > 0) && (i % DMA_BLOCK_SIZE == 0)) {
			c = c + 1;
		}
		*(((char *)dst11) + i) = DST_CHAR;
	}

	/* dma_async_tx_descriptor */
	desc_tx = dmaengine_prep_dma_memcpy(dma_test_chan, dst_phys, src_phys, \
					TRANS_SIZE, DMA_CTRL_ACK | DMA_PREP_INTERRUPT);
	pr_info("--- desc_tx:%lx\n", desc_tx);
	if (!desc_tx) {
		pr_info("device_prep_dma_memcpy error\n");
		return -EIO;
	}
	desc_tx->callback = dma_complete_check;
	desc_tx->callback_param = NULL;

	cookie = dmaengine_submit(desc_tx);
	printk("--- dma tx_submit --- %lx \n", cookie);
	if (dma_submit_error(cookie))
		printk("Failed to dma tx_submit\n");

	printk("--- dma_async_issue_pending\n");
	dma_async_issue_pending(dma_test_chan);

	pr_info("--- dma_test_status : %d \n", dma_test_status);
	return 0;
}

static int __init axi_dma_init(void)
{
	int i = 0;

	dma_test_status = DMA_ERROR;
	pr_info("axi_dma_test OK! -----n:%d ----- dma_test_status: %d\n", n, dma_test_status);
	axi_dma_test_1();

	i = memcmp(src11, dst11, TRANS_SIZE);
	if (i == 0) {
		printk("COPY OK --second--memcmp-------- %d\n", i);
	}
	else {
		printk("COPY ERROR --second--memcmp-------- %d\n", i);
	}

	/* Module paramete n, By default, only the last 10 characters are viewed. */
	if (n == DEFAULT_STEP) {
		show_result(TRANS_SIZE - 10, TRANS_SIZE, 1);
	} else if (n > 0 && n <= 1000) {
		show_result(0, TRANS_SIZE, 1000);;
	} else if (n > 1000 && n < TRANS_SIZE) {
		show_result(0, TRANS_SIZE, n);
	}

	return 0;
}

static void __exit axi_dma_exit(void)
{
	dma_free_coherent(dma_test_chan->device->dev, TRANS_SIZE, dst11, dst_phys);
	dma_free_coherent(dma_test_chan->device->dev, TRANS_SIZE, src11, src_phys);
	dma_release_channel(dma_test_chan);
	pr_info("axi_dma_exit OK!\n");
}

module_init(axi_dma_init);
module_exit(axi_dma_exit);

MODULE_AUTHOR("Xiaomi Huwei19");
MODULE_DESCRIPTION("AXI DMAC Single channel transmission test driver");
MODULE_LICENSE("GPL");
