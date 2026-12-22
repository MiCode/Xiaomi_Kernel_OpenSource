// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/icmp.h>
#include <linux/ip.h>
#include <linux/module.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/netfilter_ipv6.h>
#include <linux/sysctl.h>
#include <linux/skbuff.h>
#include <linux/types.h>
#include <net/ip.h>
#include <net/route.h>

#include "sfp.h"
#include "sfp_hash.h"

extern spinlock_t mgr_lock;
static void sfp_conntrack_in(struct net *net, u_int8_t pf,
			     unsigned int hooknum,
			     struct sk_buff *skb)
{
	enum ip_conntrack_info ctinfo;
	struct nf_conn *ct = nf_ct_get(skb, &ctinfo);
	enum ip_conntrack_dir dir;
	struct nf_conntrack_tuple *tuple;
	u8  l4proto;
	struct sfp_mgr_fwd_tuple_hash *tuple_hash;
	struct sfp_conn *sfp_ct;
	u32 hash;

	/* packets behind rst may not have a ct */
	if (!ct)
		return;

	dir = CTINFO2DIR(ctinfo);
	tuple = &ct->tuplehash[dir].tuple;
	l4proto = tuple->dst.protonum;

	if (l4proto != IP_L4_PROTO_TCP)
		return;

	if (!sfp_tcp_flag_chk(ct))
		return;

	FP_PRT_DBG(FP_PRT_DETAIL, "sfp_hook: fin or rst.\n");

	/* Check whether is created */
	hash = sfp_hash_conntrack(tuple);
	rcu_read_lock_bh();
	hlist_for_each_entry_rcu(tuple_hash,
				 &mgr_fwd_entries[hash],
				 entry_lst) {
		if (sfp_ct_tuple_equal(tuple_hash, tuple)) {
			sfp_ct = sfp_ct_tuplehash_to_ctrack(tuple_hash);
			spin_lock_bh(&mgr_lock);
			if (sfp_tcp_fin_chk(ct) &&
			    sfp_ct->fin_rst_flag == 0) {
				FP_PRT_DBG(FP_PRT_DETAIL,
					   "fin, 2MSL start %p\n",
					   sfp_ct);

				mod_timer(&sfp_ct->timeout,
					  jiffies + SFP_TCP_TIME_WAIT);
				sfp_ct->fin_rst_flag++;
			} else if (sfp_tcp_rst_chk(ct) &&
				sfp_ct->fin_rst_flag < SFP_RST_FLAG) {
				FP_PRT_DBG(FP_PRT_DETAIL,
					   "rst, will delete 10s later %p\n",
					   sfp_ct);

				mod_timer(&sfp_ct->timeout,
					  jiffies + SFP_TCP_CT_WAITING);
				sfp_ct->fin_rst_flag += SFP_RST_FLAG;
			}
			spin_unlock_bh(&mgr_lock);
			rcu_read_unlock_bh();
			return;
		}
	}
	rcu_read_unlock_bh();
}

static unsigned int nf_soft_fastpath_process(struct sk_buff *skb)
{
	int out_index = 0;
	int ret = 0;
	int err = 0;
	struct net_device *dev;

	ret = soft_fastpath_process(SFP_INTERFACE_LTE,
				    (void *)skb,
					NULL, NULL, &out_index);

	FP_PRT_DBG(FP_PRT_DETAIL,
		    "SFP RESULT: ret=%d out_index=%d skb->len=%u\n",
		    ret, out_index, skb->len);

	if (!ret) {
		dev = sfp_netdev_get_by_index(out_index);
		if (!dev) {
			pr_warn("SFP XMIT: dev not found, ifindex=%d, pkt dropped\n",
			       out_index);
			dev_kfree_skb_any(skb);
			return NF_STOLEN;
		}

		/* update skb dev */
		skb->dev = dev;

		FP_PRT_DBG(FP_PRT_DETAIL,
			    "SFP XMIT: dev=%s out_ifindex=%d\n",
			    dev->name, out_index);
		err = dev_queue_xmit(skb);
		if (err)
			pr_warn("SFP XMIT: ifindex=%d, xmit err=%d\n",
					out_index, err);
		dev_put(dev);
		return NF_STOLEN;
	}

	FP_PRT_DBG(FP_PRT_DETAIL,
		    "SFP SLOW PATH: ret=%d\n", ret);
	return NF_ACCEPT;
}

static unsigned int ipv4_sfp_post_routing(void *priv,
					  struct sk_buff *skb,
					  const struct nf_hook_state *state)
{
	/* Skip P2P communication sharing traffic by interface name */
	if (state->out && strstr(state->out->name, "p2p"))
		return NF_ACCEPT;

	if (sysctl_net_sfp_enable == 1 && sysctl_net_sfp_tether_scheme == 1)
		return nf_soft_fastpath_process(skb);
	return NF_ACCEPT;
}

static unsigned int ipv6_sfp_post_routing(void *priv,
					  struct sk_buff *skb,
					  const struct nf_hook_state *state)
{
	/* Skip P2P communication sharing traffic by interface name */
	if (state->out && strstr(state->out->name, "p2p"))
		return NF_ACCEPT;

	if (sysctl_net_sfp_enable == 1 && sysctl_net_sfp_tether_scheme == 1)
		return nf_soft_fastpath_process(skb);
	return NF_ACCEPT;
}

static unsigned int nf_v4_sfp_conntrack_in(struct net *net, u_int8_t pf,
					   unsigned int hooknum,
					   struct sk_buff *skb)
{
	sfp_conntrack_in(net, pf, hooknum, skb);
	return NF_ACCEPT;
}

static unsigned int ipv4_sfp_conntrack_in(void *priv,
					  struct sk_buff *skb,
					  const struct nf_hook_state *state)
{
	return nf_v4_sfp_conntrack_in(state->net, PF_INET, state->hook, skb);
}

static unsigned int
ipv4_sfp_conntrack_forward(void *priv,
			   struct sk_buff *skb,
			   const struct nf_hook_state *state)
{
	/* Skip P2P communication sharing traffic by interface name */
	if (state->in && strstr(state->in->name, "p2p"))
		return NF_ACCEPT;

	sfp_filter_mgr_fwd_create_entries(PF_INET, skb);
	return NF_ACCEPT;
}

static unsigned int nf_v6_sfp_conntrack_in(struct net *net, u_int8_t pf,
					   unsigned int hooknum,
					   struct sk_buff *skb)
{
	sfp_conntrack_in(net, pf, hooknum, skb);
	return NF_ACCEPT;
}

static unsigned int ipv6_sfp_conntrack_in(void *priv,
					  struct sk_buff *skb,
					  const struct nf_hook_state *state)
{
	return nf_v6_sfp_conntrack_in(state->net, PF_INET6, state->hook, skb);
}

static unsigned int
ipv6_sfp_conntrack_forward(void *priv,
			   struct sk_buff *skb,
			   const struct nf_hook_state *state)
{
	/* Skip P2P communication sharing traffic by interface name */
	if (state->in && strstr(state->in->name, "p2p"))
		return NF_ACCEPT;

	sfp_filter_mgr_fwd_create_entries(PF_INET6, skb);
	return NF_ACCEPT;
}

static struct nf_hook_ops ipv4_sfp_conntrack_ops[] __read_mostly = {
	{
		.hook		= ipv4_sfp_conntrack_in,
		.pf		= NFPROTO_IPV4,
		.hooknum	= NF_INET_FORWARD,
		.priority	= NF_IP_PRI_CONNTRACK - 1,
	},
	{
		.hook		= ipv4_sfp_conntrack_forward,
		.pf		= NFPROTO_IPV4,
		.hooknum	= NF_INET_FORWARD,
		.priority	= NF_IP_PRI_CONNTRACK_CONFIRM - 1,
	},
	/*
	 * SFP POSTROUTING hook: runs after DNAT (PREROUTING +100) and
	 * SNAT (POSTROUTING +100) to avoid double packet modification.
	 * Priority +101 ensures NAT has completed before SFP modifies
	 * the packet headers.
	 */
	{
		.hook		= ipv4_sfp_post_routing,
		.pf		= NFPROTO_IPV4,
		.hooknum	= NF_INET_POST_ROUTING,
		.priority	= NF_IP_PRI_NAT_SRC + 1,
	},
};

static struct nf_hook_ops ipv6_sfp_conntrack_ops[] __read_mostly = {
	{
		.hook		= ipv6_sfp_conntrack_in,
		.pf		= NFPROTO_IPV6,
		.hooknum	= NF_INET_FORWARD,
		.priority	= NF_IP6_PRI_CONNTRACK - 1,
	},
	{
		.hook		= ipv6_sfp_conntrack_forward,
		.pf		= NFPROTO_IPV6,
		.hooknum	= NF_INET_FORWARD,
		.priority	= NF_IP_PRI_CONNTRACK_CONFIRM - 1,
	},
	{
		.hook		= ipv6_sfp_post_routing,
		.pf		= NFPROTO_IPV6,
		.hooknum	= NF_INET_POST_ROUTING,
		.priority	= NF_IP_PRI_NAT_SRC + 1,
	},
};

int __init nf_sfp_conntrack_init(void)
{
	int ret;

	ret = nf_register_net_hooks(&init_net, ipv4_sfp_conntrack_ops,
				    ARRAY_SIZE(ipv4_sfp_conntrack_ops));
	if (ret < 0) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "v4 can't register hooks.\n");
		return ret;
	}
	ret = nf_register_net_hooks(&init_net, ipv6_sfp_conntrack_ops,
				    ARRAY_SIZE(ipv6_sfp_conntrack_ops));
	if (ret < 0) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "v6 can't register hooks.\n");
		return ret;
	}
	return ret;
}

void nf_sfp_conntrack_exit(void)
{
	nf_unregister_net_hooks(&init_net, ipv4_sfp_conntrack_ops,
							ARRAY_SIZE(ipv4_sfp_conntrack_ops));
	nf_unregister_net_hooks(&init_net, ipv6_sfp_conntrack_ops,
							ARRAY_SIZE(ipv6_sfp_conntrack_ops));
}

