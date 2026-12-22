// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/init.h>
#include <linux/kmemleak.h>
#include <linux/mm.h>
#include <linux/module.h>
#include <linux/netdevice.h>
#include <linux/ratelimit.h>
#include <linux/slab.h>
#include <linux/socket.h>
#include <linux/sysctl.h>
#include <linux/vmalloc.h>
#include <net/ip.h>
#include <net/sock.h>
#include <net/net_ratelimit.h>
#include <net/busy_poll.h>
#include <net/pkt_sched.h>

#include "sfp.h"

int sysctl_net_sfp_enable  __read_mostly = 1;
int sysctl_net_sfp_tether_scheme  __read_mostly = 1;
int sysctl_tcp_aging_time  __read_mostly = DEFAULT_SFP_TCP_AGING_TIME;
int sysctl_udp_aging_time  __read_mostly = DEFAULT_SFP_UDP_AGING_TIME;

int get_sfp_tether_scheme(void)
{
	return 1; /* Always use software fast path */
}
EXPORT_SYMBOL(get_sfp_tether_scheme);

void set_sfp_tether_scheme(int tether_scheme)
{
	FP_PRT_DBG(FP_PRT_WARN, "set tether_scheme to %d (ignored, always 1)\n", tether_scheme);
}
EXPORT_SYMBOL(set_sfp_tether_scheme);

static struct ctl_table net_sfp_table[] = {
#if IS_ENABLED(CONFIG_NET)
	{
		.procname	= "sfp_tcp_aging_time",
		.data		= &sysctl_tcp_aging_time,
		.maxlen		= sizeof(u32),
		.mode		= 0664,
		.proc_handler	= proc_dointvec
	},
	{
		.procname	= "sfp_udp_aging_time",
		.data		= &sysctl_udp_aging_time,
		.maxlen		= sizeof(u32),
		.mode		= 0664,
		.proc_handler	= proc_dointvec
	},
#endif /* CONFIG_NET */
	{ }
};

static __net_init int sysctl_sfp_net_init(struct net *net)
{
	return 0;
}

static __net_exit void sysctl_sfp_net_exit(struct net *net)
{
}

static struct pernet_operations sysctl_sfp_ops __net_initdata = {
	.init = sysctl_sfp_net_init,
	.exit = sysctl_sfp_net_exit,
};

int __init sysctl_sfp_init(void)
{
	pr_info("Registering sysctl_sfp\n");
	register_net_sysctl(&init_net, "net/sfp", net_sfp_table);
	return register_pernet_subsys(&sysctl_sfp_ops);
}

void sysctl_sfp_exit(void)
{
	pr_debug("Unregistering sysctl_sfp\n");

	unregister_pernet_subsys(&sysctl_sfp_ops);
}

