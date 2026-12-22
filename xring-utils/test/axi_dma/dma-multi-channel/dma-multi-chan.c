// SPDX-License-Identifier:  GPL-2.0
/**
 * Multi-channel polling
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
#include <asm/io.h>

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

static int dma_test_status = DMA_ERROR;  /* test status */
int n = DEFAULT_STEP;  /* Module parameters used to specify the step size for printing test data */
module_param(n, int, S_IRUGO | S_IWUSR);

struct dma_test {
	struct dma_chan *dma_test_chan[CHANNEL_NUM];
	dma_addr_t src_phys[CHANNEL_NUM];  /* Source physical address */
	dma_addr_t dst_phys[CHANNEL_NUM];  /* Destination physical address */
	void *src11[CHANNEL_NUM];  /* Source virtual address */
	void *dst11[CHANNEL_NUM];  /* Destination virtual address */
	int chan_index;  /* channel index */
};
struct dma_test *test;

/**
 * Prints characters at the specified step size
 * @start: start address
 * @end: end address
 * @step: step size
 * @index: test channel number
 */
void show_result(__u64 start, __u64 end, __u64 step, int index)
{
	int i;
	for (i = start; i < end; i += step) {
		pr_info("channle: %d -- src11[%d]:%x   dst11[%d]:%x\n", index,
				i, *(((char *)(test->src11[index])) + i),
				i, *(((char *)(test->dst11[index])) + i));
	}
}

void dma_complete_check(void *arg)
{
	int ret = 0;
	dma_test_status = DMA_SUCCESS;

	ret = memcmp(test->src11[*((int *)arg)], test->dst11[*((int *)arg)], TRANS_SIZE);
	if (ret == 0) {
		pr_info("COPY OK --- dma_cmp --%s-- %d\n",
				dma_chan_name(test->dma_test_chan[test->chan_index]), ret);
	}
	else {
		pr_info("COPY ERROR --- dma_cmp --%s-- %d\n",
				dma_chan_name(test->dma_test_chan[test->chan_index]), ret);
	}
}

static int axi_dma_test_1(void)
{
	struct dma_async_tx_descriptor *desc_tx = NULL;
	dma_cookie_t cookie;
	dma_cap_mask_t mask;
	int i;
	int j;
	char c;

	dma_cap_zero(mask);
	dma_cap_set(DMA_MEMCPY, mask);

	test = kmalloc(sizeof(struct dma_test), GFP_KERNEL);
	if (!test) {
		pr_info("error\n");
		return -ENOMEM;
	}

	/* request channel */
	for (i = 0; i < CHANNEL_NUM; i++) {
		test->dma_test_chan[i] = dma_request_channel(mask, 0, NULL);
		pr_info("--- dma_request_channel ---- chan: %s  -- %lx\n",
					dma_chan_name(test->dma_test_chan[i]), test->dma_test_chan[i]);
		if (!test->dma_test_chan[i])
			return -1;
		pr_info("--- dma_request_channel is OK !\n");
		test->chan_index = i;

		/* coherent memory */
		test->src11[i] = dma_alloc_coherent(test->dma_test_chan[i]->device->dev,
							TRANS_SIZE, &test->src_phys[i], GFP_KERNEL | GFP_DMA);
		if (NULL == test->src11[i]) {
			printk("can't alloc buffer for src\n");
			return -ENOMEM;
		}
		pr_info("---%s---- src_phys:%lx    src11:%lx\n",
				dma_chan_name(test->dma_test_chan[i]), test->src_phys[i], test->src11[i]);

		test->dst11[i] = dma_alloc_coherent(test->dma_test_chan[i]->device->dev,
							TRANS_SIZE, &test->dst_phys[i], GFP_KERNEL | GFP_DMA);
		if (NULL == test->dst11[i]) {
			printk("can't alloc buffer for dst\n");
			return -ENOMEM;
		}
		pr_info("---%s---- dst_phys:%lx    dst11:%lx\n",
				dma_chan_name(test->dma_test_chan[i]), test->dst_phys[i], test->dst11[i]);

		c = SRC_CHAR;
		/* block size(LLI): 262144 */
		for (j = 0; j < TRANS_SIZE; j++) {
			if ((j > 0) && (j % DMA_BLOCK_SIZE == 0)) {
				c = c + 1;
			}
			*(((char *)(test->src11[i])) + j) = c;
			*(((char *)(test->dst11[i])) + j) = DST_CHAR;
		}

		/* dma_async_tx_descriptor */
		desc_tx = dmaengine_prep_dma_memcpy(test->dma_test_chan[i],
						test->dst_phys[i], test->src_phys[i], TRANS_SIZE,
						DMA_CTRL_ACK | DMA_PREP_INTERRUPT);
		pr_info("--%s----- desc_tx:%lx\n", dma_chan_name(test->dma_test_chan[i]), desc_tx);
		if (!desc_tx) {
			pr_info("device_prep_dma_memcpy error\n");
			return -EIO;
		}
		desc_tx->callback = dma_complete_check;
		desc_tx->callback_param = (void *)(&i);

		cookie = dmaengine_submit(desc_tx);
		pr_info("--%s----- dma tx_submit --- %lx \n", dma_chan_name(test->dma_test_chan[i]), cookie);
		if (dma_submit_error(cookie))
			pr_info("Failed to dma tx_submit---%s\n", dma_chan_name(test->dma_test_chan[i]));

		pr_info("--%s-------dma_async_issue_pending\n", dma_chan_name(test->dma_test_chan[i]));
		dma_async_issue_pending(test->dma_test_chan[i]);

		/* Module paramete n, By default, only the last 5 characters are viewed. */
		if (n == DEFAULT_STEP) {
			show_result(TRANS_SIZE - 5, TRANS_SIZE, 1, i);
		} else if (n > 0 && n <= 1000) {
			show_result(0, TRANS_SIZE, 1000, i);
		} else if (n > 100 && n < TRANS_SIZE) {
			show_result(0, TRANS_SIZE, n, i);
		}

		pr_info("--- %s -----dma_test_status : %d \n",
				dma_chan_name(test->dma_test_chan[i]), dma_test_status);
		dma_test_status = DMA_ERROR;
	}

	return 0;
}

static int __init axi_dma_init(void)
{
	dma_test_status = DMA_ERROR;
	pr_info("axi_dma_test OK! -----n:%d ----- dma_test_status: %d\n", n, dma_test_status);
	axi_dma_test_1();
	return 0;
}

static void __exit axi_dma_exit(void)
{
	int i;

	for (i = 0; i < CHANNEL_NUM; i++) {
		pr_info("release channel:%s\n", dma_chan_name(test->dma_test_chan[i]));
		pr_info("src_phys:%lx    src11:%lx\n", test->src_phys[i], test->src11[i]);
		pr_info("dst_phys:%lx    dst11:%lx\n", test->dst_phys[i], test->dst11[i]);
		dma_free_coherent(test->dma_test_chan[i]->device->dev,
						TRANS_SIZE, test->dst11[i], test->dst_phys[i]);
		dma_free_coherent(test->dma_test_chan[i]->device->dev,
						TRANS_SIZE, test->src11[i], test->src_phys[i]);
		dma_release_channel(test->dma_test_chan[i]);
		pr_info("-------------OK----------------\n");
	}
	kfree(test);
	pr_info("axi_dma_exit OK!\n");
}

module_init(axi_dma_init);
module_exit(axi_dma_exit);

MODULE_AUTHOR("Xiaomi Huwei19");
MODULE_DESCRIPTION("AXI DMAC Multi-Channel polling test driver");
MODULE_LICENSE("GPL");
