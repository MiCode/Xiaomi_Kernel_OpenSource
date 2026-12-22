// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2022-2025 XiaoMi, Inc.
 */

#include <linux/device.h>
#include <linux/etherdevice.h>
#include <linux/icmp.h>
#include <linux/icmpv6.h>
#include <linux/in.h>
#include <linux/inetdevice.h>
#include <linux/ip.h>
#include <linux/kernel.h>
#include <linux/module.h>
#include <linux/netdevice.h>
#include <linux/netfilter/nf_conntrack_common.h>
#include <linux/netfilter/x_tables.h>
#include <linux/of_device.h>
#include <linux/platform_device.h>
#include <linux/proc_fs.h>
#include <linux/rculist.h>
#include <linux/skbuff.h>
#include <linux/spinlock.h>
#include <linux/string.h>
#include <linux/tcp.h>
#include <linux/timer.h>
#include <linux/types.h>
#include <linux/version.h>
#include <linux/of.h>
#include <linux/mod_devicetable.h>
#include <net/addrconf.h>
#include <net/arp.h>
#include <net/ip6_route.h>
#include <net/net_namespace.h>
#include <net/netfilter/nf_nat.h>
#include <net/netfilter/nf_conntrack.h>
#include <net/netfilter/nf_conntrack_tuple.h>
#include <net/netfilter/nf_conntrack_l4proto.h>
#include <net/netfilter/nf_conntrack_core.h>
#include <net/route.h>

#include "sfp.h"
#include "sfp_hash.h"

#define SFP_UDP_PORT_SIZE 10
#define SFP_TCP_PORT_SIZE 10

unsigned int udp_port[SFP_UDP_PORT_SIZE] = {5501, 5502, 53, 67, 1701, 500, 4500};
unsigned int tcp_port[SFP_TCP_PORT_SIZE] = {21};
int udp_port_index = 7;
int tcp_port_index = 1;

#define CHK_HASH_TBL_SIZE (sizeof(struct hd_hash_tbl) != 8)

spinlock_t mgr_lock;/* Spinlock for sfp */
/* Entry in manager */
struct hlist_head mgr_fwd_entries[SFP_ENTRIES_HASH_SIZE];
static const char * const sfp_netdev[] = {
				    "wlan",
				    "usb",
				    "seth",
				    NULL
				  };

static bool is_relevant_protocol(u8 proto, struct nf_conntrack_tuple *tuple)
{
	/* For now we only knw how to handle NAT rules for TCP/UDP protocols */
	/* So we disregard everything else */
	switch (proto) {
	case IP_L4_PROTO_TCP:
	case IP_L4_PROTO_UDP:
		return true;
	case IP_L4_PROTO_ICMP:
		if (tuple->dst.u.icmp.type == ICMP_ECHO ||
		    tuple->dst.u.icmp.type == ICMP_ECHOREPLY)
			return true;
		break;
	case IP_L4_PROTO_ICMP6:
		if (tuple->dst.u.icmp.type == ICMPV6_ECHO_REQUEST ||
		    tuple->dst.u.icmp.type == ICMPV6_ECHO_REPLY)
			return true;
		break;
	default:
		return false;
	}
	return false;
}

static bool sfp_prot_check(u8 proto, struct nf_conntrack_tuple *tuple)
{
	return is_relevant_protocol(proto, tuple);
}

/*
 * If the port need to be passed to linux, return true.
 */
static bool is_filter_port(u8 l4proto, u16 src_port, u16 dst_port)
{
	int i;

	/* We want to pass FTP control stream packets to Linux */
	if (l4proto == IPPROTO_TCP) {
		for (i = 0; i < tcp_port_index; i++) {
			if (src_port == tcp_port[i] ||
			    dst_port == tcp_port[i])
				return true;
		}
	} else if (l4proto == IPPROTO_UDP) {
		for (i = 0; i < udp_port_index; i++) {
			if (src_port == udp_port[i] ||
			    dst_port == udp_port[i])
				return true;
		}
	}
	return false;
}

/* When sfp_ct is created, the default value of sfp_ct->used is 2,
 * because sfp_ct is associated with tuplehash[IP_CT_DIR_ORIGINAL]
 * and tuplehash[IP_CT_DIR_REPLY]. The value of sfp_ct->used is 1,
 * when we delete tuplehash[IP_CT_DIR_ORIGINAL], so it will delete
 * sfp_ct timer before free sfp_ct. When the value becomes 0, sfp_ct
 * will be freed.
 */
static void sfp_mgr_fwd_entry_free(struct rcu_head *head)
{
	struct sfp_mgr_fwd_tuple_hash *sfp_hash;
	struct sfp_conn *sfp_ct;

	sfp_hash = container_of(head, struct sfp_mgr_fwd_tuple_hash, rcu);
	sfp_ct = sfp_ct_tuplehash_to_ctrack(sfp_hash);
	if (sfp_ct && refcount_dec_and_test(&sfp_ct->used)) {
		FP_PRT_DBG(FP_PRT_DEBUG, "sfp_ct free %p\n", sfp_ct);
		kfree(sfp_ct);
	} else if (sfp_ct) {
		FP_PRT_DBG(FP_PRT_DEBUG, "del sfp_ct timer\n");
		timer_delete_sync(&sfp_ct->timeout);
	}
}

int sfp_mgr_fwd_entry_delete(const struct nf_conntrack_tuple *tuple)
{
	u32 hash;
	struct sfp_mgr_fwd_tuple_hash *tuple_hash;
	struct sfp_conn *sfp_ct;
	struct sfp_mgr_fwd_tuple_hash *orig_tuplehash;
	struct sfp_mgr_fwd_tuple_hash *reply_tuplehash;

	hash = sfp_hash_conntrack(tuple);
	rcu_read_lock_bh();
	hlist_for_each_entry_rcu(tuple_hash,
				 &mgr_fwd_entries[hash],
				 entry_lst) {
		if (!sfp_ct_tuple_equal(tuple_hash, tuple))
			continue;

		sfp_sync_with_nfl_ct(tuple);
		sfp_ct = sfp_ct_tuplehash_to_ctrack(tuple_hash);
		orig_tuplehash = &sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL];
		reply_tuplehash = &sfp_ct->tuplehash[IP_CT_DIR_REPLY];

		delete_in_sfp_fwd_table(orig_tuplehash);
		delete_in_sfp_fwd_table(reply_tuplehash);

		hlist_del_rcu(&orig_tuplehash->entry_lst);
		call_rcu(&orig_tuplehash->rcu,
			 sfp_mgr_fwd_entry_free);

		hlist_del_rcu(&reply_tuplehash->entry_lst);
		call_rcu(&reply_tuplehash->rcu,
			 sfp_mgr_fwd_entry_free);
		break;
	}
	rcu_read_unlock_bh();

	return 0;
}

//static void sfp_mgr_fwd_death_by_timeout(unsigned long ul_fwd_entry_conn)
static void sfp_mgr_fwd_death_by_timeout(struct timer_list *t)
{
	struct sfp_conn *sfp_entry = timer_container_of(sfp_entry, t, timeout);
	//sfp_entry = (struct sfp_conn *)ul_fwd_entry_conn;
	struct sfp_mgr_fwd_tuple_hash *tuplehash_original;
	struct sfp_mgr_fwd_tuple_hash *tuplehash_reply;

	if (!sfp_entry) {
		FP_PRT_DBG(FP_PRT_ERR, "sfp_entry was free when time out.\n");
		return;
	}

	tuplehash_original = &sfp_entry->tuplehash[IP_CT_DIR_ORIGINAL];
	tuplehash_reply = &sfp_entry->tuplehash[IP_CT_DIR_REPLY];

	FP_PRT_DBG(FP_PRT_DEBUG, "SFP:<<check death by timeout(%p)>>.\n",
		   sfp_entry);

	spin_lock_bh(&mgr_lock);
	delete_in_sfp_fwd_table(&sfp_entry->tuplehash[IP_CT_DIR_ORIGINAL]);
	delete_in_sfp_fwd_table(&sfp_entry->tuplehash[IP_CT_DIR_REPLY]);

	fp_prt_tuple_info(FP_PRT_DEBUG,
			   &sfp_entry->tuplehash[IP_CT_DIR_ORIGINAL].tuple);
	fp_prt_tuple_info(FP_PRT_DEBUG,
			   &sfp_entry->tuplehash[IP_CT_DIR_REPLY].tuple);

	rcu_read_lock_bh();

	if (tuplehash_original->entry_lst.pprev != LIST_POISON2) {
		hlist_del_rcu(&sfp_entry->tuplehash[IP_CT_DIR_ORIGINAL].entry_lst);
		call_rcu(&sfp_entry->tuplehash[IP_CT_DIR_ORIGINAL].rcu,
			 sfp_mgr_fwd_entry_free);
	}

	if (tuplehash_reply->entry_lst.pprev != LIST_POISON2) {
		hlist_del_rcu(&sfp_entry->tuplehash[IP_CT_DIR_REPLY].entry_lst);
		call_rcu(&sfp_entry->tuplehash[IP_CT_DIR_REPLY].rcu,
			 sfp_mgr_fwd_entry_free);
	}

	rcu_read_unlock_bh();
	spin_unlock_bh(&mgr_lock);
}

static int sfp_tuple_to_fwd_entries(struct nf_conntrack_tuple *tuple,
				    struct nf_conntrack_tuple *target_tuple,
				    struct sfp_mgr_fwd_tuple *fwd_entry)
{
	if (!tuple || !target_tuple || !fwd_entry)
		return 1;

	fwd_entry->orig_info.src_ip.all[0] = tuple->src.u3.all[0];
	fwd_entry->orig_info.src_ip.all[1] = tuple->src.u3.all[1];
	fwd_entry->orig_info.src_ip.all[2] = tuple->src.u3.all[2];
	fwd_entry->orig_info.src_ip.all[3] = tuple->src.u3.all[3];
	fwd_entry->orig_info.dst_ip.all[0]  = tuple->dst.u3.all[0];
	fwd_entry->orig_info.dst_ip.all[1]  = tuple->dst.u3.all[1];
	fwd_entry->orig_info.dst_ip.all[2]  = tuple->dst.u3.all[2];
	fwd_entry->orig_info.dst_ip.all[3]  = tuple->dst.u3.all[3];
	fwd_entry->orig_info.l3_proto = tuple->src.l3num;
	fwd_entry->trans_info.l3_proto = tuple->src.l3num;
	fwd_entry->orig_info.l4_proto = tuple->dst.protonum;
	fwd_entry->trans_info.l4_proto = tuple->dst.protonum;
	fwd_entry->orig_info.src_l4_info.all = tuple->src.u.all;
	fwd_entry->orig_info.dst_l4_info.all = tuple->dst.u.all;
	/*Transform*/
	fwd_entry->trans_info.src_ip.all[0] = target_tuple->dst.u3.all[0];
	fwd_entry->trans_info.src_ip.all[1] = target_tuple->dst.u3.all[1];
	fwd_entry->trans_info.src_ip.all[2] = target_tuple->dst.u3.all[2];
	fwd_entry->trans_info.src_ip.all[3] = target_tuple->dst.u3.all[3];
	fwd_entry->trans_info.dst_ip.all[0] = target_tuple->src.u3.all[0];
	fwd_entry->trans_info.dst_ip.all[1] = target_tuple->src.u3.all[1];
	fwd_entry->trans_info.dst_ip.all[2] = target_tuple->src.u3.all[2];
	fwd_entry->trans_info.dst_ip.all[3] = target_tuple->src.u3.all[3];

	fwd_entry->trans_info.src_l4_info.all = target_tuple->dst.u.all;
	fwd_entry->trans_info.dst_l4_info.all = target_tuple->src.u.all;

	return 0;
}

static int sfp_get_ip_version(struct sk_buff *skb)
{
	struct iphdr *iphdr = ip_hdr(skb);

	if (iphdr->version == 0x04)
		return 1;
	else
		return 0;
}

static struct neighbour *
sfp_dst_get_neighbour(struct dst_entry *dst, void *daddr, int is_v4)
{
	struct neighbour *neigh;
	const struct in6_addr *nexthop6;
	u32 nexthop4;

	if (is_v4) {
		nexthop4 =
			(__force u32)rt_nexthop((struct rtable *)dst,
			*(__be32 *)daddr);
		neigh = __ipv4_neigh_lookup_noref(dst->dev, nexthop4);
	} else {
		nexthop6 =
			rt6_nexthop((struct rt6_info *)dst,
				    (struct in6_addr *)daddr);
		neigh = __ipv6_neigh_lookup_noref(dst->dev, nexthop6);
	}
	if (neigh)
		neigh_hold(neigh);

	return neigh;
}

static bool sfp_get_mac_by_ipaddr(union nf_inet_addr *addr,
				  u8 *mac_addr, int is_v4)
{
	struct neighbour *neigh;
	struct rtable *rt;
	struct rt6_info *rt6;
	struct dst_entry *dst;
	struct net_device *mac_dev;

	/*
	 * Look up the rtable entry for the IP address then get the hardware
	 * address from its neighbour structure.  This means this work when the
	 * neighbours are routers too.
	 */
	if (likely(is_v4)) {
		rt = ip_route_output(&init_net, addr->ip, 0, 0, 0, 0);
		if (IS_ERR(rt))
			goto ret_fail;

		dst = (struct dst_entry *)rt;
	} else {
		rt6 = rt6_lookup(&init_net, &addr->in6, NULL, 0, NULL, 0);
		if (!rt6)
			goto ret_fail;

		dst = (struct dst_entry *)rt6;
	}

	rcu_read_lock();
	neigh = sfp_dst_get_neighbour(dst, addr, is_v4);
	if (unlikely(!neigh)) {
		rcu_read_unlock();
		dst_release(dst);
		goto ret_fail;
	}

	if (unlikely(!(neigh->nud_state & NUD_VALID))) {
		rcu_read_unlock();
		neigh_release(neigh);
		dst_release(dst);
		goto ret_fail;
	}

	mac_dev = neigh->dev;
	if (!mac_dev) {
		rcu_read_unlock();
		neigh_release(neigh);
		dst_release(dst);
		goto ret_fail;
	}

	memcpy(mac_addr, neigh->ha, (size_t)mac_dev->addr_len);

	rcu_read_unlock();
	neigh_release(neigh);
	dst_release(dst);

	return true;

ret_fail:
	if (is_v4) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "failed to find MAC address for IP: %pI4\n",
			   &addr->ip);
	} else {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "failed to find MAC address for IP: %pI6\n",
			   addr->ip6);
	}

	return false;
}

static bool sfp_ct_mac_init(struct sk_buff *skb,
			    struct nf_conn *ct,
			    struct sfp_conn *sfp_ct)
{
	enum ip_conntrack_info ctinfo;
	int dir;
	u8 orig_src[ETH_ALEN];
	u8 orig_dst[ETH_ALEN];
	u8 reply_src[ETH_ALEN];
	u8 reply_dst[ETH_ALEN];
	u8 *in_src, *in_dst, *out_src, *out_dst;
	char *skb_mac = skb_mac_header(skb);
	int is_v4 = sfp_get_ip_version(skb);
	char *def_mac = "000000";
	struct rtable *rt = skb_rtable(skb);
	struct sfp_mgr_fwd_tuple_hash *thptr;

	nf_ct_get(skb, &ctinfo);
	dir = CTINFO2DIR(ctinfo);

	if (dir == IP_CT_DIR_REPLY) {
		in_src = reply_src;
		in_dst = reply_dst;
		out_src = orig_src;
		out_dst = orig_dst;
	} else {
		in_src = orig_src;
		in_dst = orig_dst;
		out_src = reply_src;
		out_dst = reply_dst;
	}

	mac_addr_copy(in_src, skb_mac + 6);
	mac_addr_copy(in_dst, skb_mac);

	if (rt->dst.dev->flags & IFF_NOARP) {
		FP_PRT_DBG(FP_PRT_DEBUG, "noarp iface\n");
		mac_addr_copy(out_dst, rt->dst.dev->dev_addr);
		mac_addr_copy(out_src, (u8 *)def_mac);
	} else {
		if (!sfp_get_mac_by_ipaddr(&ct->tuplehash[!dir].tuple.src.u3,
					   out_src, is_v4)) {
			FP_PRT_DBG(FP_PRT_WARN, "get orig_src_mac fail\n");
			return false;
		}

		mac_addr_copy(out_dst, rt->dst.dev->dev_addr);
	}

	FP_PRT_DBG(FP_PRT_DEBUG,
		   "orig src mac: %02x.%02x.%02x.%02x.%02x.%02x\n",
		   orig_src[0], orig_src[1], orig_src[2],
		   orig_src[3], orig_src[4], orig_src[5]);
	FP_PRT_DBG(FP_PRT_DEBUG,
		   "orig dst mac: %02x.%02x.%02x.%02x.%02x.%02x\n",
		   orig_dst[0], orig_dst[1], orig_dst[2],
		   orig_dst[3], orig_dst[4], orig_dst[5]);
	FP_PRT_DBG(FP_PRT_DEBUG,
		   "reply src mac: %02x.%02x.%02x.%02x.%02x.%02x\n",
		   reply_src[0], reply_src[1], reply_src[2],
		   reply_src[3], reply_src[4], reply_src[5]);
	FP_PRT_DBG(FP_PRT_DEBUG,
		   "reply dst mac: %02x.%02x.%02x.%02x.%02x.%02x\n",
		   reply_dst[0], reply_dst[1], reply_dst[2],
		   reply_dst[3], reply_dst[4], reply_dst[5]);

	thptr = &sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL];
	mac_addr_copy(thptr->ssfp_fwd_tuple.orig_mac_info.src_mac,
		      orig_src);
	mac_addr_copy(thptr->ssfp_fwd_tuple.orig_mac_info.dst_mac,
		      orig_dst);
	mac_addr_copy(thptr->ssfp_fwd_tuple.trans_mac_info.src_mac,
		      reply_dst);
	mac_addr_copy(thptr->ssfp_fwd_tuple.trans_mac_info.dst_mac,
		      reply_src);

	thptr = &sfp_ct->tuplehash[IP_CT_DIR_REPLY];
	mac_addr_copy(thptr->ssfp_fwd_tuple.orig_mac_info.src_mac,
		      reply_src);
	mac_addr_copy(thptr->ssfp_fwd_tuple.orig_mac_info.dst_mac,
		      reply_dst);
	mac_addr_copy(thptr->ssfp_fwd_tuple.trans_mac_info.src_mac,
		      orig_dst);
	mac_addr_copy(thptr->ssfp_fwd_tuple.trans_mac_info.dst_mac,
		      orig_src);

	return true;
}

int sfp_ct_init(struct nf_conn *ct, struct sfp_conn *sfp_ct)
{
	struct nf_conntrack_tuple *tuple1;
	struct nf_conntrack_tuple *tuple2;
	struct nf_conntrack_tuple *tuple;
	struct sfp_mgr_fwd_tuple *fwd_tuple1;
	struct sfp_mgr_fwd_tuple *fwd_tuple2;

	tuple = &ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple;

	rcu_read_lock_bh();
	sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple =
		ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple;
	sfp_ct->tuplehash[IP_CT_DIR_REPLY].tuple =
		ct->tuplehash[IP_CT_DIR_REPLY].tuple;

	tuple1 = &sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple;
	tuple2 = &sfp_ct->tuplehash[IP_CT_DIR_REPLY].tuple;

	fwd_tuple1 = &sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL].ssfp_fwd_tuple;
	sfp_tuple_to_fwd_entries(tuple1, tuple2, fwd_tuple1);
	fwd_tuple2 = &sfp_ct->tuplehash[IP_CT_DIR_REPLY].ssfp_fwd_tuple;
	sfp_tuple_to_fwd_entries(tuple2, tuple1, fwd_tuple2);

	timer_setup(&sfp_ct->timeout,
		    sfp_mgr_fwd_death_by_timeout,
		    0);

	if (tuple1->dst.protonum == IP_L4_PROTO_TCP)
		sfp_ct->timeout.expires = jiffies + sysctl_tcp_aging_time;
	else
		sfp_ct->timeout.expires = jiffies + sysctl_udp_aging_time;

	refcount_set(&sfp_ct->used, 2);
	sfp_ct->sfp_status |= SFP_CT_FLAG_WHOLE;
	sfp_ct->insert_flag = 1;
	add_timer(&sfp_ct->timeout);

	rcu_read_unlock_bh();

	fp_prt_tuple_info(FP_PRT_WARN,
			   &sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple);
	fp_prt_tuple_info(FP_PRT_WARN,
			   &sfp_ct->tuplehash[IP_CT_DIR_REPLY].tuple);

	return 0;
}

static bool sfp_check_filter_port(struct nf_conntrack_tuple *tuple, u8 l4proto)
{
	u16 src_port = 0;
	u16 dst_port = 0;

	if (l4proto == IPPROTO_TCP) {
		src_port = ntohs(tuple->src.u.tcp.port);
		dst_port = ntohs(tuple->dst.u.tcp.port);
	} else if (l4proto == IPPROTO_UDP) {
		src_port = ntohs(tuple->src.u.udp.port);
		dst_port = ntohs(tuple->dst.u.udp.port);
	}

	return is_filter_port(l4proto, src_port, dst_port);
}

static int create_mgr_fwd_entries_in_forward(struct sk_buff *skb,
					     struct nf_conn *ct,
					     int in_ifindex,
					     int out_ifindex)
{
	struct sfp_conn *new_sfp_ct;
	struct sfp_mgr_fwd_tuple_hash *tuple_hash;
	struct nf_conntrack_tuple *tuple =
		&ct->tuplehash[IP_CT_DIR_REPLY].tuple;
	struct sfp_mgr_fwd_tuple_hash *orig_hashtuple;
	struct sfp_mgr_fwd_tuple_hash *reply_hashtuple;
	u8 l4proto = tuple->dst.protonum;
	u32 hash, hash_inv;

	/* Check whether is created */
	rcu_read_lock_bh();
	hash = sfp_hash_conntrack(tuple);
	hlist_for_each_entry_rcu(tuple_hash,
				 &mgr_fwd_entries[hash],
				 entry_lst) {
		if (sfp_ct_tuple_equal(tuple_hash, tuple)) {
			FP_PRT_DBG(FP_PRT_DEBUG, "tuple hash exist, ignore.\n");
			rcu_read_unlock_bh();
			return 1;
		}
	}

	new_sfp_ct = kmalloc(sizeof(*new_sfp_ct), GFP_ATOMIC);

	if (!new_sfp_ct) {
		rcu_read_unlock_bh();
		return -ENOMEM;
	}

	FP_PRT_DBG(FP_PRT_DEBUG, "new sfp struct (%p)\n", new_sfp_ct);
	memset(new_sfp_ct, 0, sizeof(struct sfp_conn));

	if (!sfp_ct_mac_init(skb, ct, new_sfp_ct)) {
		FP_PRT_DBG(FP_PRT_ERR,
			   "sfp init mac fail, delete (%p)\n", new_sfp_ct);
		kfree(new_sfp_ct);
		rcu_read_unlock_bh();
		return 1;
	}

	sfp_ct_init(ct, new_sfp_ct);
	/* Out net device id */
	tuple_hash = &new_sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL];
	tuple_hash->ssfp_fwd_tuple.in_ifindex = in_ifindex;
	tuple_hash->ssfp_fwd_tuple.out_ifindex = out_ifindex;

	tuple_hash = &new_sfp_ct->tuplehash[IP_CT_DIR_REPLY];
	tuple_hash->ssfp_fwd_tuple.in_ifindex = out_ifindex;
	tuple_hash->ssfp_fwd_tuple.out_ifindex = in_ifindex;

	orig_hashtuple = &new_sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL];
	reply_hashtuple = &new_sfp_ct->tuplehash[IP_CT_DIR_REPLY];

	hash = sfp_hash_conntrack(&orig_hashtuple->tuple);
	new_sfp_ct->hash[IP_CT_DIR_ORIGINAL] = hash;
	hlist_add_head_rcu(&orig_hashtuple->entry_lst,
			   &mgr_fwd_entries[hash]);

	hash_inv = sfp_hash_conntrack(&reply_hashtuple->tuple);
	new_sfp_ct->hash[IP_CT_DIR_REPLY] = hash_inv;
	hlist_add_head_rcu(&reply_hashtuple->entry_lst,
			   &mgr_fwd_entries[hash_inv]);

	FP_PRT_DBG(FP_PRT_DEBUG,
		   "add mgr tbl, orig_hash[%u], reply_hash[%u]\n",
		   hash, hash_inv);
	rcu_read_unlock_bh();

	if (l4proto == IP_L4_PROTO_UDP ||
	    l4proto == IP_L4_PROTO_ICMP || l4proto == IP_L4_PROTO_ICMP6) {
		sfp_fwd_hash_add(new_sfp_ct);
	}

	if (l4proto == IP_L4_PROTO_TCP) {
		ct->proto.tcp.seen[0].flags |= IP_CT_TCP_FLAG_BE_LIBERAL;
		ct->proto.tcp.seen[1].flags |= IP_CT_TCP_FLAG_BE_LIBERAL;
	}

	return 0;
}


static bool sfp_clatd_dev_check(struct net_device *dev)
{
	if (strncasecmp(dev->name, "v4-", 3) == 0)
		return true;

	return false;
}

static bool sfp_ppp_tun_dev_check(struct net_device *dev)
{
	if (strstr(dev->name, "ppp") || strstr(dev->name, "tun"))
		return true;

	return false;
}

/*
 * Hook 1: in FORWARD
 * create a new mgr forward entry
 */
int sfp_filter_mgr_fwd_create_entries(u8 pf, struct sk_buff *skb)
{
	enum ip_conntrack_info ctinfo;
	struct net *net;
	struct nf_conn *ct;
	struct rtable *rt;
	struct nf_conntrack_tuple *tuple;
	int in_ifindex;
	int out_ifindex;
	u8  l4proto;
	int dir;

	if (!get_sfp_enable())
		return 0;

	ct = nf_ct_get(skb, &ctinfo);
	if (!ct)
		return 0;

	if (!test_bit(IPS_CONFIRMED_BIT, &ct->status))
		return 0;

	tuple = &ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple;

	/*
	 * we may fail to get l4proto from a fragment pkt,
	 * we better pass frags to the Network.
	 */
	l4proto = tuple->dst.protonum;
	dir = CTINFO2DIR(ctinfo);

	if (l4proto == IPPROTO_TCP && sfp_tcp_flag_chk(ct))
		return 0;

	net = nf_ct_net(ct);
	rt = skb_rtable(skb);

	if (dir == IP_CT_DIR_ORIGINAL) {
		if (l4proto == IPPROTO_TCP &&
		    test_bit(IPS_ASSURED_BIT, &ct->status))
			sfp_mgr_fwd_ct_tcp_sure(ct);

		if (l4proto != IPPROTO_UDP)
			return 0;
	}

	net = nf_ct_net(ct);
	rt = skb_rtable(skb);

	if (!net || !rt) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "invalid net or rt, won't create sfp\n");
		return 0;
	}

	if (sfp_clatd_dev_check(rt->dst.dev)) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "clatd check failed, won't create sfp\n");
		return 0;
	}

	if (sfp_ppp_tun_dev_check(skb->dev) ||
	    sfp_ppp_tun_dev_check(rt->dst.dev)) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "ppp/tun check failed, won't create sfp\n");
		return 0;
	}

	if (!sfp_prot_check(l4proto, tuple)) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "protocol not supported, won't create sfp\n");
		return 0;
	}

	if (sfp_check_filter_port(tuple, l4proto)) {
		FP_PRT_DBG(FP_PRT_DEBUG,
			   "port filted, won't create sfp\n");
		return 0;
	}

	if (dir == IP_CT_DIR_REPLY) {
		out_ifindex = skb->dev->ifindex;
		in_ifindex = rt->dst.dev->ifindex;
	} else {
		in_ifindex = skb->dev->ifindex;
		out_ifindex = rt->dst.dev->ifindex;
	}

	FP_PRT_DBG(FP_PRT_DEBUG, "iface info [%s %d, %s %d], dir %d\n",
		   rt->dst.dev->name, in_ifindex, skb->dev->name,
		   out_ifindex, dir);
	create_mgr_fwd_entries_in_forward(skb, ct,
					  in_ifindex, out_ifindex);

	return 0;
}

/*
 * In PREROUTING hook.
 * 1. confirm the udp fwd entry
 * 2. using the skb to update the entries in mac info.
 */
int sfp_update_mgr_fwd_entries(struct sk_buff *skb,
			       struct nf_conntrack_tuple *tuple)
{
	u32 hash;
	struct sfp_mgr_fwd_tuple_hash *curr_fwd_hash;
	struct sfp_mgr_fwd_tuple_hash *target_hash;
	struct sfp_mgr_fwd_tuple *f_tuple;
	struct sfp_conn *sfp_ct;
	u8 macaddrs[12];
	u8 *dstmac;
	u8 *srcmac;
	u8 dir;

	if (!get_sfp_enable())
		return 0;

	if (!is_relevant_protocol(tuple->dst.protonum, tuple))
		return 2;

	hash = sfp_hash_conntrack(tuple);
	rcu_read_lock_bh();
	hlist_for_each_entry_rcu(curr_fwd_hash,
				 &mgr_fwd_entries[hash],
				 entry_lst) {
		if (sfp_ct_tuple_equal(curr_fwd_hash, tuple)) {
			sfp_ct = sfp_ct_tuplehash_to_ctrack(curr_fwd_hash);
			dir = curr_fwd_hash->tuple.dst.dir;
			f_tuple = &sfp_ct->tuplehash[dir].ssfp_fwd_tuple;
			target_hash = &sfp_ct->tuplehash[!dir];
			if (skb->mac_header) {
				memcpy(macaddrs, skb_mac_header(skb), 12);
				dir = curr_fwd_hash->tuple.dst.dir;
				dstmac = f_tuple->orig_mac_info.dst_mac;
				mac_addr_copy(dstmac, macaddrs);
				srcmac = f_tuple->orig_mac_info.src_mac;
				mac_addr_copy(srcmac, macaddrs + 6);
				dir = !dir;
				dstmac = f_tuple->trans_mac_info.dst_mac;
				mac_addr_copy(dstmac, macaddrs + 6);
				srcmac = f_tuple->trans_mac_info.src_mac;
				mac_addr_copy(srcmac, macaddrs);
			}
			sfp_ct->sfp_status |= SFP_CT_FLAG_PREROUTING;
			if (sfp_ct->sfp_status == SFP_CT_FLAG_WHOLE) {
				sfp_tuple_to_fwd_entries(&curr_fwd_hash->tuple,
							 &target_hash->tuple,
							 &curr_fwd_hash->ssfp_fwd_tuple);
				sfp_tuple_to_fwd_entries(&target_hash->tuple,
							 &curr_fwd_hash->tuple,
							 &target_hash->ssfp_fwd_tuple);
				FP_PRT_DBG(FP_PRT_DEBUG,
					   "PREROUTING:sfp need update mac and transform info[%u]\n",
					    hash);
				FP_PRT_DBG(FP_PRT_DEBUG, "---ORIGINAL---\n");
				fp_prt_tuple_info(FP_PRT_DEBUG,
						   &sfp_ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple);
				FP_PRT_DBG(FP_PRT_DEBUG, "---NEW REPLY---\n");
				fp_prt_tuple_info(FP_PRT_DEBUG,
						   &sfp_ct->tuplehash[IP_CT_DIR_REPLY].tuple);
				FP_PRT_DBG(FP_PRT_DEBUG, " OUT-index = %d\n",
					   curr_fwd_hash->ssfp_fwd_tuple.out_ifindex);
				FP_PRT_DBG(FP_PRT_DEBUG,
					   "PREROUTING:the sfp [%u] has whole info.\n",
					   hash);
				/*Add udp ct to fwd table*/
				if (curr_fwd_hash->tuple.dst.protonum ==
					IP_L4_PROTO_UDP ||
					curr_fwd_hash->tuple.dst.protonum ==
					IP_L4_PROTO_ICMP ||
					curr_fwd_hash->tuple.dst.protonum ==
					IP_L4_PROTO_ICMP6) {
					add_in_sfp_fwd_table(curr_fwd_hash,
							     sfp_ct);
					add_in_sfp_fwd_table(target_hash,
							     sfp_ct);
				}
			}
			break;
		}
	}
	rcu_read_unlock_bh();
	return 0;
}

/*
 * For tcp connection, after three-way handshake,
 * the ct is sure,and the sfp also need sure.
 */
int sfp_mgr_fwd_ct_tcp_sure(struct nf_conn *ct)
{
	struct nf_conntrack_tuple *tuple;
	struct sfp_mgr_fwd_tuple_hash *curr_fwd_hash;
	struct sfp_mgr_fwd_tuple_hash *target_hash;
	struct sfp_conn *sfp_ct;
	u32 hash;
	u8 dir;

	tuple =
	(struct nf_conntrack_tuple *)&ct->tuplehash[IP_CT_DIR_ORIGINAL].tuple;
	hash = sfp_hash_conntrack(tuple);
	rcu_read_lock_bh();
	hlist_for_each_entry_rcu(curr_fwd_hash,
				 &mgr_fwd_entries[hash],
				 entry_lst) {
		if (sfp_ct_tuple_equal(curr_fwd_hash, tuple)) {
			/*Get sfp_conn in sfp*/
			sfp_ct = sfp_ct_tuplehash_to_ctrack(curr_fwd_hash);
			if (!sfp_ct->tcp_sure_flag) {
				dir = curr_fwd_hash->tuple.dst.dir;
				target_hash = &sfp_ct->tuplehash[!dir];

				mod_timer(&sfp_ct->timeout,
					  jiffies + SFP_TCP_ESTABLISHED_TIME);
				FP_PRT_DBG(FP_PRT_DEBUG,
					   "insert new fwd entry [%u]\n", hash);
				fp_prt_tuple_info(FP_PRT_DEBUG,
						   &curr_fwd_hash->tuple);
				fp_prt_tuple_info(FP_PRT_DEBUG,
						   &target_hash->tuple);
				sfp_ct->tcp_sure_flag = 1;

				sfp_fwd_hash_add(sfp_ct);
			}
			break;
		}
	}
	rcu_read_unlock_bh();
	return 0;
}

int sfp_mgr_entry_ct_confirmed(struct nf_conntrack_tuple  *tuple)
{
	int hash;
	int confirm = 0;
	struct sfp_mgr_fwd_tuple_hash *tuple_hash;

	rcu_read_lock_bh();
	hash = sfp_hash_conntrack(tuple);
	hlist_for_each_entry_rcu(tuple_hash,
				 &mgr_fwd_entries[hash],
				 entry_lst) {
		if (sfp_ct_tuple_equal(tuple_hash, tuple))
			confirm = 1;
	}
	rcu_read_unlock_bh();
	fp_prt_tuple_info(FP_PRT_DEBUG, tuple);
	return confirm;
}

static int sfp_check_netdevice_change(struct net_device *dev)
{
	int i = 0;
	int ifindex = 0;

	dev_hold(dev);
	while (sfp_netdev[i]) {
		if ((dev->name[0] != '\0') &&
		    (strncasecmp(dev->name, sfp_netdev[i],
				 strlen(sfp_netdev[i])) == 0)
		   ) {
			ifindex = dev->ifindex;
			break;
		}
		i++;
	}
	dev_put(dev);
	return ifindex;
}

void sfp_clear_fwd_table(int ifindex)
{
	struct sfp_mgr_fwd_tuple_hash *tuple_hash;
	struct hlist_node *tmp;
	int i;

	if (ifindex == 0)
		return;

	spin_lock_bh(&mgr_lock);
	rcu_read_lock_bh();
	for (i = 0; i < SFP_ENTRIES_HASH_SIZE; i++) {
		hlist_for_each_entry_safe(tuple_hash, tmp,
					  &mgr_fwd_entries[i],
					  entry_lst) {
			if (tuple_hash->ssfp_fwd_tuple.in_ifindex == ifindex ||
			    tuple_hash->ssfp_fwd_tuple.out_ifindex == ifindex) {
				hlist_del_rcu(&tuple_hash->entry_lst);
				delete_in_sfp_fwd_table(tuple_hash);
				call_rcu(&tuple_hash->rcu,
					 sfp_mgr_fwd_entry_free);
			}
		}
	}
	rcu_read_unlock_bh();
	spin_unlock_bh(&mgr_lock);
}

/* Clear the whole sfp entries hash table. */
void clear_sfp_mgr_table(void)
{
	struct sfp_mgr_fwd_tuple_hash *tuple_hash;
	struct hlist_node *tmp;
	int i;

	FP_PRT_DBG(FP_PRT_DEBUG, "SFP: Clearing all forward entries\n");
	rcu_read_lock_bh();
	for (i = 0; i < SFP_ENTRIES_HASH_SIZE; i++) {
		hlist_for_each_entry_safe(tuple_hash, tmp,
					 &mgr_fwd_entries[i],
					 entry_lst) {
			hlist_del_rcu(&tuple_hash->entry_lst);
			call_rcu(&tuple_hash->rcu, sfp_mgr_fwd_entry_free);
		}
	}
	rcu_read_unlock_bh();
}

static int sfp_if_netdev_event_handler(struct notifier_block *nb,
				       unsigned long event, void *ptr)
{
	int ifindex;
	struct net_device *dev = netdev_notifier_info_to_dev(ptr);

	FP_PRT_DBG(FP_PRT_DEBUG,
		   "iface_stat: netdev_event():ev=0x%lx name=%s\n",
		   event, dev ? dev->name : "");

	switch (event) {
	case NETDEV_DOWN:
		/*Do something for sfp tables*/
		ifindex = sfp_check_netdevice_change(dev);
		FP_PRT_DBG(FP_PRT_WARN,
			   "iface_stat: DOWN dev ifindex = %d\n",
			   ifindex);
		sfp_clear_fwd_table(ifindex);
		break;
	case NETDEV_REGISTER:
		if (sfp_clatd_dev_check(dev)) {
			sysctl_net_sfp_enable = 0;
			clear_sfp_fwd_table();
			clear_sfp_mgr_table();
			FP_PRT_DBG(FP_PRT_WARN,
				   "clatd check succeeded, won't enable sfp\n");
		}
		break;
	case NETDEV_UNREGISTER:
		if (sfp_clatd_dev_check(dev)) {
			sysctl_net_sfp_enable = 1;
			FP_PRT_DBG(FP_PRT_WARN,
				   "clatd check failed, re-enable sfp\n");
		}
		break;
	}

	return NOTIFY_DONE;
}

static struct notifier_block sfp_if_netdev_notifier_blk = {
	.notifier_call = sfp_if_netdev_event_handler,
};

int sfp_mgr_proc_enable(void)
{
	int err;

	FP_PRT_DBG(FP_PRT_DEBUG, "Network Fast Processing Enabled\n");
	err = register_netdevice_notifier(&sfp_if_netdev_notifier_blk);
	return 0;
}

void sfp_mgr_proc_disable(void)
{
	unregister_netdevice_notifier(&sfp_if_netdev_notifier_blk);
	FP_PRT_DBG(FP_PRT_DEBUG, "Network Fast Processing Disabled\n");

	/*Clear fwd table*/
	clear_sfp_fwd_table();

	/*Clear mgr table*/
	clear_sfp_mgr_table();
}

/* Initialize sfp entries hash table. */
static void sfp_entries_hash_init(void)
{
	int i;

	FP_PRT_DBG(FP_PRT_DEBUG, "initializing sfp entries hash table.\n");
	for (i = 0; i < SFP_ENTRIES_HASH_SIZE; i++) {
		INIT_HLIST_HEAD(&mgr_fwd_entries[i]);
		INIT_HLIST_HEAD(&sfp_fwd_entries[i]);
	}
}

static int __init init_sfp_module(void)
{
	spin_lock_init(&mgr_lock);
	sfp_entries_hash_init();

	sfp_proc_create();
	nf_sfp_conntrack_init();
	sfp_netlink_init();
	sysctl_sfp_init();
	if (sysctl_net_sfp_enable == 1)
		sfp_mgr_proc_enable();

	return 0;
}

static void __exit exit_sfp_module(void)
{
	sfp_mgr_disable();
	nfp_proc_exit();
	nf_sfp_conntrack_exit();
	sfp_netlink_exit();
	sysctl_sfp_exit();
}

late_initcall(init_sfp_module);
module_exit(exit_sfp_module);
MODULE_ALIAS("platform:sfp");
MODULE_DESCRIPTION("Software Fast Path (SFP) network acceleration driver");
MODULE_AUTHOR("zhanghanghang@xiaomi.com");
MODULE_LICENSE("GPL v2");
