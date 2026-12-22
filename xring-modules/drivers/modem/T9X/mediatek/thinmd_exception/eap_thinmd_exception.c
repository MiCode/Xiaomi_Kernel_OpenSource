// SPDX-License-Identifier: GPL-2.0
/*
 * Copyright (c) 2019 MediaTek Inc.
 */

#include <linux/miscdevice.h>
#include <linux/module.h>
#include <linux/of.h>

#if IS_ENABLED(CONFIG_DEVICE_MODULES_DRM_MEDIATEK)
#include <mtk_drm_assert_ext.h>
#endif

/* Kernel IOCTL interface */
struct aee_dal_show {
	char msg[1024];
};

struct aee_dal_setcolor {
	unsigned int foreground;
	unsigned int background;
	unsigned int screencolor;
};

#define AEEIOCTL_DAL_SHOW       _IOW('p', 0x01, struct aee_dal_show)
#define AEEIOCTL_SETCOLOR       _IOW('p', 0x03, struct aee_dal_setcolor)

/******************************************************************************
 * Thinmd EE File operations
 *****************************************************************************/
static int thinmd_ee_open(struct inode *inode, struct file *filp) {
    if (strncmp(current->comm, "mtk_thinmd", 10))
		return -1;
	pr_debug("%s:%d:%d\n", __func__,
			MAJOR(inode->i_rdev), MINOR(inode->i_rdev));
	return 0;
}

static int thinmd_ee_release(struct inode *inode, struct file *filp)
{
	pr_debug("%s:%d:%d\n", __func__,
			MAJOR(inode->i_rdev), MINOR(inode->i_rdev));
	return 0;
}

static long thinmd_ee_ioctl(struct file *file, unsigned int cmd, unsigned long arg)
{
    int ret = 0;
	struct aee_dal_show *dal_show;
	struct aee_dal_setcolor dal_setcolor;

    switch (cmd) {
	case AEEIOCTL_DAL_SHOW:
		/* It's troublesome to allocate more than
		 * 1KB size on stack
		 */
		dal_show = kzalloc(sizeof(struct aee_dal_show), GFP_KERNEL);
		if (!dal_show) {
			ret = -EFAULT;
			goto EXIT;
		}

		if (copy_from_user(dal_show,
				(struct aee_dal_show __user *)arg,
				sizeof(struct aee_dal_show))) {
			ret = -EFAULT;
			goto OUT;
		}

		/* Try to prevent overrun */
		dal_show->msg[sizeof(dal_show->msg) - 1] = 0;
#if IS_ENABLED(CONFIG_DEVICE_MODULES_DRM_MEDIATEK)
		pr_debug("AEE CALL DAL_Printf now\n");
		DAL_Printf("%s", dal_show->msg);
#else
		pr_info("AEE DAL_SHOW failed: drm module not enabled\n");
#endif

OUT:
		kfree(dal_show);
		dal_show = NULL;
		goto EXIT;
	case AEEIOCTL_SETCOLOR:
		if (copy_from_user(&dal_setcolor,
				(struct aee_dal_setcolor __user *)arg,
				sizeof(struct aee_dal_setcolor))) {
			ret = -EFAULT;
			goto EXIT;
		}
#if IS_ENABLED(CONFIG_DEVICE_MODULES_DRM_MEDIATEK)
		pr_debug("AEE CALL DAL_SetColor now\n");
		DAL_SetColor(dal_setcolor.foreground,
				dal_setcolor.background);
		pr_debug("AEE CALL DAL_SetScreenColor now\n");
		DAL_SetScreenColor(dal_setcolor.screencolor);
#else
		pr_info("AEE DAL_SETCOLOR failed: drm module not enabled\n");
#endif
		break;
	default:
		ret = -EINVAL;
	}

EXIT:
    return ret;
}

/******************************************************************************
 * Module related
 *****************************************************************************/
static const struct file_operations thinmd_ee_fops = {
	.owner = THIS_MODULE,
	.open = thinmd_ee_open,
	.release = thinmd_ee_release,
	.unlocked_ioctl = thinmd_ee_ioctl,
#ifdef CONFIG_COMPAT
	.compat_ioctl = thinmd_ee_ioctl,
#endif
};

static struct miscdevice thinmd_ee_dev = {
	.minor = MISC_DYNAMIC_MINOR,
	.name = "thinmd_ee",
	.fops = &thinmd_ee_fops,
	.mode = 0666,
};

static int __init thinmd_ee_init(void)
{
	int err;

	err = misc_register(&thinmd_ee_dev);
	if (unlikely(err)) {
		pr_info("thinmd: failed to register thinmd ee device!\n");
	}

	return err;
}

static void __exit thinmd_ee_exit(void)
{
	misc_deregister(&thinmd_ee_dev);
}

module_init(thinmd_ee_init);
module_exit(thinmd_ee_exit);

MODULE_LICENSE("GPL");
MODULE_DESCRIPTION("MediaTek Thinmd Exception Driver");
MODULE_AUTHOR("MediaTek Inc.");
