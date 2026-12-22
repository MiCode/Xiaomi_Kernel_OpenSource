#ifndef _XRING_WB_H_
#define _XRING_WB_H_

#include <linux/types.h>

#define WB_STRIPE_NUM_MAX              (40)
#define CMDLIST_CH_MAX_NODE_COUNT      (128)

enum WB_RETVAL {
	RET_WB_OK = 0,
	RET_WB_PROCESS_FAIL,
	RET_WB_OCCUPIED,
};

/**
 * struct frame_info - Frame processing information for WB
 * @stripe_count: Number of stripes in the layer
 * @cmdlist: Command list configuration
 *   @node_num: Number of command list nodes
 *   @node_ids: User-space pointer to array of node IDs
 * @perf_level: WB core clock profile level (calculated by HAL)
 * @ddr_bandwidth: DDR bandwidth request (calculated by HAL)
 *
 * Contains all information needed for WB (Video Enhancement Unit) to process
 * a single layer frame, including stripe configuration, command list nodes,
 * and hardware resource requirements.
 */
struct frame_info {
	int stripe_count;
	struct {
		int node_num;
		__s64 __user *node_ids;
	} cmdlist;

	int perf_level;
	__u64 ddr_bandwidth;

	bool drm_enable;
};

/* IOCTL commands */
#define WB_IOCTL_MAGIC 'W'
#define WB_PROCESS                       _IOWR(WB_IOCTL_MAGIC, 0x1, struct frame_info)
#define WB_SET_PERF_LEVEL                _IOWR(WB_IOCTL_MAGIC, 0x3, int)

#endif /* _XRING_WB_H_ */
