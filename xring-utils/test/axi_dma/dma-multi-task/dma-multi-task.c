// SPDX-License-Identifier: GPL-2.0-only
/**
 * Asynchronization Multi-taske and Multi-Channel
 */
#define pr_fmt(fmt) KBUILD_MODNAME ": " fmt

#include <linux/err.h>
#include <linux/delay.h>
#include <linux/dma-mapping.h>
#include <linux/dmaengine.h>
#include <linux/freezer.h>
#include <linux/init.h>
#include <linux/kthread.h>
#include <linux/sched/task.h>
#include <linux/module.h>
#include <linux/moduleparam.h>
#include <linux/random.h>
#include <linux/slab.h>
#include <linux/wait.h>
#include <linux/errno.h>
#include <linux/list.h>

#define THREAD_PRE_CHANNEL	(1)
#define DMA_BLOCK_SIZE		(262144)  /* Block size is 256KB */
#define WIDTH_BYTE			(4)  /* 32 bit */
#define LLI_NUM				(1)
#define TRANS_SIZE			(DMA_BLOCK_SIZE * WIDTH_BYTE * LLI_NUM)  /* block=262144, width=32bit->4byte, LLI = 4 */
#define CHANNEL_NUM			(3)  /* test channel number, revisability */

#define DMA_ERROR			(-1)
#define DMA_SUCCESS			(0)
#define DEFAULT_STEP		(DMA_BLOCK_SIZE - 1)
#define SRC_CHAR			('0')
#define DST_CHAR			(0x55)

struct dma_test_thread {
	struct list_head node_th;	/* Thead List node */
	struct task_struct *task;	/* task */
	struct dma_chan *chan;		/* DMA Channel */
	dma_addr_t src_p;			/* Source physical address */
	dma_addr_t dst_p;			/* Destination physical address */
	void *src_v;				/* Source virtual address */
	void *dst_v;				/* Destination virtual address */
	struct dma_async_tx_descriptor *tx;  /* memory copy descriptor */
};

struct dma_test_chan {
	struct list_head	node_chan;	/* Channel List node */
	struct dma_chan		*chan;		/* DMA Channel */
	struct list_head	threads;	/* Thread list top */
};

/* Channel List top */
struct list_head *chan_top;

/**
 * Prints characters at the specified step size
 * @thread: struct dma_test_thread
 * @start: start address
 * @end: end address
 * @step: step size
 */
void show_result(struct dma_test_thread *thread, __u64 start, __u64 end, __u64 step)
{
	int i;
	pr_info("show_result start -------thread: %s\n", thread->task->comm);
	for (i = start; i < end; i += step) {
		printk("src11[%d]:%x   dst11[%d]:%x\n",
				i, *(((char *)thread->src_v) + i),
				i, *(((char *)thread->dst_v) + i));
	}
	pr_info("show_result end\n====================\n");
}

static void dma_test_callback(void *arg)
{
	int ret = 0;
	struct dma_test_thread *thread = arg;
	if (!thread) {
		printk("arg is not thread\n");
	}

	ret = memcmp(thread->src_v, thread->dst_v, TRANS_SIZE);
	if (ret == 0)
		printk("COPY OK ----%s---- %d\n", thread->task->comm, ret);
	else
		printk("COPY ERROR ----%s---- %d\n", thread->task->comm, ret);
}

static int dma_test_func(void *data)
{
	dma_cookie_t cookie;
	struct dma_test_thread *thread = (struct dma_test_thread *)data;

	pr_info("dma_test_func -------Thread: %s\n", thread->task->comm);

	cookie = dmaengine_submit(thread->tx);
	if (dma_submit_error(cookie)) {
		pr_info("submit error\n");
		return -1;
	}

	dma_async_issue_pending(thread->chan);

	return 0;
}

static int dmatest_add_channel(struct dma_chan *chan)
{
	struct dma_test_chan *dma_test_ch;
	struct dma_test_thread *thread;
	unsigned int i;
	int j;
	char c;

	dma_test_ch = kmalloc(sizeof(struct dma_test_chan), GFP_KERNEL);
	if (!dma_test_ch) {
		pr_warn("No memory for %s\n", dma_chan_name(chan));
		return -ENOMEM;
	}
	dma_test_ch->chan = chan;
	INIT_LIST_HEAD(&dma_test_ch->threads);

	/* each Channel alloc THREAD_PRE_CHANNEL Thread */
	for (i = 0; i < THREAD_PRE_CHANNEL; i++) {
		thread = kzalloc(sizeof(struct dma_test_thread), GFP_KERNEL);
		if (!thread) {
			pr_warn("No memory for %s-%u\n", dma_chan_name(chan), i);
			return -ENOMEM;
		}
		thread->chan = chan;
		thread->task = kthread_create(dma_test_func, thread, "%s-m2m-%u", dma_chan_name(chan), i);
		if (IS_ERR(thread->task)) {
			pr_warn("Failed to create thread %s-%u\n", dma_chan_name(chan), i);
			kfree(thread);
			return -ENOMEM;
		}

		thread->src_v = dma_alloc_coherent(chan->device->dev, TRANS_SIZE, &thread->src_p, GFP_KERNEL | GFP_DMA);
		if (thread->src_v == NULL) {
			printk("can't alloc buffer for src\n");
			return -ENOMEM;
		}
		pr_info("src_p:%lx    src_v:%lx\n", thread->src_p, thread->src_v);

		thread->dst_v = dma_alloc_coherent(chan->device->dev, TRANS_SIZE, &thread->dst_p, GFP_KERNEL | GFP_DMA);
		if (thread->dst_v == NULL) {
			printk("can't alloc buffer for dst\n");
			return -ENOMEM;
		}
		pr_info("dst_p:%lx    dst_v:%lx\n", thread->dst_p, thread->dst_v);

		c = SRC_CHAR;
		/* block size: 262144 */
		for (j = 0; j < TRANS_SIZE; j++) {
			*(((char *)thread->src_v) + j) = c;
			if ((j > 0) && (j % DMA_BLOCK_SIZE == 0)) {
				c = c + 1;
			}
			*(((char *)thread->dst_v) + j) = DST_CHAR;
		}

		/* dma_async_tx_descriptor */
		thread->tx = dmaengine_prep_dma_memcpy(thread->chan, thread->dst_p, thread->src_p,
						TRANS_SIZE, DMA_CTRL_ACK | DMA_PREP_INTERRUPT);
		pr_info("------- desc_tx:%lx\n", thread->tx);
		if (!thread->tx) {
			pr_info("device_prep_dma_memcpy descriptor alloc error\n");
			return -EIO;
		}
		thread->tx->callback = dma_test_callback;
		thread->tx->callback_param = thread;

		/* srcbuf and dstbuf are allocated by the thread itself */
		get_task_struct(thread->task);
		/* Add the thread under the channel to the thread list */
		list_add_tail(&(thread->node_th), &(dma_test_ch->threads));
	}

	/* Adds a channel to the channel list */
	list_add_tail(&(dma_test_ch->node_chan), chan_top);
	pr_info("=======Added %d threads using %s=========\n", THREAD_PRE_CHANNEL, dma_chan_name(chan));

	return 0;
}

static int __init dmatest_init(void)
{
	int i;
	dma_cap_mask_t mask;
	struct dma_chan *chan;
	struct dma_test_chan *chan_pos;
	struct dma_test_thread *th_ops;

	pr_info("DMA ------multi channel, multi task------ dmatest_init\n");

	chan_top = kmalloc(sizeof(struct list_head), GFP_KERNEL);
	if (!chan_top) {
		pr_warn("No memory for chan_top\n");
		return -ENOMEM;
	}
	INIT_LIST_HEAD(chan_top);

	dma_cap_zero(mask);
	dma_cap_set(DMA_MEMCPY, mask);

	for (i = 0; i < CHANNEL_NUM; i++) {
		chan = dma_request_channel(mask, NULL, NULL);
		if (chan) {
			if (dmatest_add_channel(chan)) {
				dma_release_channel(chan);
				break; /* add_channel failed, punt */
			}
		} else {
			break; /* no more channels available */
		}
	}

	/* Start all threads corresponding to all channels */
	list_for_each_entry(chan_pos, chan_top, node_chan) {
		list_for_each_entry(th_ops, &chan_pos->threads, node_th) {
			wake_up_process(th_ops->task);
		}
	}
	return 0;
}

static void __exit dmatest_exit(void)
{
	struct dma_test_chan *chan_pos;
	struct dma_test_thread *th_ops;

	list_for_each_entry(chan_pos, chan_top, node_chan) {
		list_for_each_entry(th_ops, &chan_pos->threads, node_th) {
			show_result(th_ops, 0, TRANS_SIZE, DEFAULT_STEP);
			kfree(th_ops);
		}
		kfree(chan_pos);
	}
	kfree(chan_top);
}

module_init(dmatest_init);
module_exit(dmatest_exit);

MODULE_AUTHOR("HUWEI19");
MODULE_DESCRIPTION("Asynchronization Multi-taske and Multi-Channel");
MODULE_LICENSE("GPL v2");
