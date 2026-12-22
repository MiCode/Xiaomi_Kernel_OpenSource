
#define pr_fmt(fmt) "miev: " fmt

#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/version.h>

static int __init miev_init_module(void)
{
	return 0;
}

static void __exit miev_exit_module(void)
{
}

module_init(miev_init_module);
module_exit(miev_exit_module);

MODULE_AUTHOR("xiaomi.com");
MODULE_DESCRIPTION("exception log transfer.");
MODULE_LICENSE("GPL");
