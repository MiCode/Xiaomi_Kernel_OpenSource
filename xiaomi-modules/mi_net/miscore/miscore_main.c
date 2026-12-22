#include <linux/ip.h>
#include <linux/kernel.h>
#include <linux/netfilter.h>
#include <linux/module.h>
#include <linux/skbuff.h>
#include <linux/tcp.h>
#include <net/tcp.h>
#include <net/udp.h>
#include <net/sock.h>
#include <net/inet_connection_sock.h>
#include <linux/udp.h>
#include <uapi/linux/netfilter_ipv4.h>
#include <linux/timer.h>
#include <net/route.h>
#include <net/ipv6.h>
#include <linux/version.h>
#include "miscore_main.h"
#include "miscore_nl.h"

/* Fix -Wmissing-prototypes: these functions are file-local. */
static struct sock *udp_get_sock(struct sk_buff *skb);
static struct sock *udp6_get_sock(struct sk_buff *skb);
static void miscore_send_link_info(void);
static void miscore_refresh_link_info(void);

#define MAX_FOREGROUND_APP_NUM 4
#define MISCORE_LINK_MAX 4

struct miscore_foreground_app_info_st
{
	int app_num;
	int app_uids[MAX_FOREGROUND_APP_NUM];
};

struct network_para_st
{
	int if_index;
	int rtt_us;
	int rtt_count;
	int uplink_tcp_normal_packets;
	int uplink_tcp_normal_bytes;
	int uplink_tcp_retrans_packets;
	int uplink_tcp_retrans_bytes;
	int uplink_udp_packets;
	int uplink_udp_bytes;
	int uplink_background_packets;
	int uplink_background_bytes;
	int downlink_tcp_normal_packets;
	int downlink_tcp_normal_bytes;
	int downlink_tcp_lost_packets;
	int downlink_tcp_lost_bytes;
	int downlink_tcp_retrans_packets;
	int downlink_tcp_retrans_bytes;
	int downlink_tcp_ooo_normal_packets;
	int downlink_tcp_ooo_bad_packets;
	int downlink_tcp_ooo_very_bad_packets;
	int downlink_udp_packets;
	int downlink_udp_bytes;
	int downlink_background_packets;
	int downlink_background_bytes;
};

struct miscore_link_info_st
{
	struct network_para_st network_para;
	char if_name[IFNAMSIZ];
};

enum downlink_tcp_pack_type {
	DOWNLINK_PACK_TYPE_NORMAL,
	DOWNLINK_PACK_TYPE_RETRANS,
	DOWNLINK_PACK_TYPE_OOO_NORMAL,
	DOWNLINK_PACK_TYPE_OOO_BAD,
	DOWNLINK_PACK_TYPE_OOO_VERY_BAD,
};

atomic_t miscore_debug = ATOMIC_INIT(0);
static atomic_t miscore_enable = ATOMIC_INIT(0);
static atomic_t miscore_period = ATOMIC_INIT(1000);   //unit:ms
static struct miscore_foreground_app_info_st miscore_foreground_app_info;
static struct miscore_link_info_st miscore_link_info[MISCORE_LINK_MAX];
static u32 miscore_link_num = 0;
static struct timer_list miscore_timer;
static int dl_ooo_normal_threshold = 20; //unit:ms
static int dl_ooo_bad_threshold = 100; //unit:ms
static int dl_ooo_very_bad_threshold = 200; //unit:ms
static spinlock_t miscore_app_lock;
static spinlock_t miscore_link_lock;


inline u32 miscore_get_uid(struct sock *sk)
{
	return (u32)sk->sk_uid.val;
}

static struct sock *udp_get_sock(struct sk_buff *skb)
{
	struct sock *sk = NULL;
	struct net *pnet = NULL;
	struct iphdr *iph = ip_hdr(skb);
	struct udphdr *uh = udp_hdr(skb);
	struct udp_table *udptable = NULL;

	if (!iph || !uh) {
		MISCORE_DEBUG("iph or uh is NULL\n");
		return NULL;
	}

	if (!skb->dev) {
		return NULL;
	}

	pnet = dev_net(skb->dev);
	if (!pnet) {
		return NULL;
	}

	udptable = pnet->ipv4.udp_table;
	if (!udptable) {
		MISCORE_DEBUG("udptable is NULL\n");
		return NULL;
	}
	MISCORE_DEBUG("before udp_get_sock:daddr=%pI4,saddr=%pI4,proto=%u,len=%d,id=%d,sport=%u,dport=%u\n",
		&iph->daddr, &iph->saddr, iph->protocol, skb->len, ntohs(iph->id), ntohs(uh->source), ntohs(uh->dest));
	sk = __udp4_lib_lookup(pnet, iph->saddr, uh->source, iph->daddr, uh->dest, inet_iif(skb), inet_sdif(skb), udptable, skb);
	if (sk && !refcount_inc_not_zero(&sk->sk_refcnt))	{
		MISCORE_DEBUG("udp_get_sock,ref=0:daddr=%pI4,saddr=%pI4,proto=%u,len=%d,id=%d,sport=%u,dport=%u\n",
			&iph->daddr, &iph->saddr, iph->protocol, skb->len, ntohs(iph->id), ntohs(uh->source), ntohs(uh->dest));
		sk = NULL;
	}

	if (sk) {
		MISCORE_DEBUG("udp_get_sock:uid=%d,daddr=%pI4,saddr=%pI4,proto=%u,len=%d,id=%d,sport=%u,dport=%u\n",
			sk->sk_uid.val, &iph->daddr, &iph->saddr, iph->protocol, skb->len, ntohs(iph->id), ntohs(uh->source), ntohs(uh->dest));
	}
	return sk;
}

static struct sock *udp6_get_sock(struct sk_buff *skb)
{
	struct sock *sk = NULL;
	struct net *pnet = NULL;
	struct ipv6hdr *ipv6h = ipv6_hdr(skb);
	struct udphdr *uh = udp_hdr(skb);
	struct udp_table *udptable = NULL;

	if (!ipv6h || !uh) {
		MISCORE_DEBUG("ipv6h or uh is NULL\n");
		return NULL;
	}

	if (!skb->dev) {
		return NULL;
	}

	pnet = dev_net(skb->dev);
	if (!pnet) {
		return NULL;
	}

	//ipv6 also use ipv4.udp_table
	udptable = pnet->ipv4.udp_table;
	if (!udptable) {
		MISCORE_DEBUG("udptable is NULL\n");
		return NULL;
	}
	MISCORE_DEBUG("before udp6_get_sock:raddr=%pI6c,laddr=%pI6c,proto=%u,len=%d,sport=%u,dport=%u\n",
		&ipv6h->daddr, &ipv6h->saddr, ipv6h->nexthdr, skb->len, ntohs(uh->source), ntohs(uh->dest));
	sk = __udp6_lib_lookup(pnet, &ipv6h->saddr, uh->source,
				    &ipv6h->daddr, uh->dest, inet6_iif(skb), inet6_sdif(skb), udptable, skb);
	if (sk && !refcount_inc_not_zero(&sk->sk_refcnt))	{
		MISCORE_DEBUG("udp6_get_sock,ref=0:raddr=%pI6c,laddr=%pI6c,proto=%u,len=%d\n",
			&ipv6h->daddr, &ipv6h->saddr, ipv6h->nexthdr, skb->len);
		sk = NULL;
	}

	if (sk) {
		MISCORE_DEBUG("udp6_get_sock:raddr=%pI6c,laddr=%pI6c,proto=%u,len=%d\n",
			&ipv6h->daddr, &ipv6h->saddr, ipv6h->nexthdr, skb->len);
	}
	return sk;
}

static bool miscore_is_foreground_app(struct sock *sk)
{
	int i;

	if (!sk) {
		return false;
	}

	spin_lock_bh(&miscore_app_lock);
	for (i = 0; i < miscore_foreground_app_info.app_num; i++) {
		if (miscore_foreground_app_info.app_uids[i] == miscore_get_uid(sk)) {
			spin_unlock_bh(&miscore_app_lock);
			return true;
		}
	}

	spin_unlock_bh(&miscore_app_lock);
	return false;
}

static struct miscore_link_info_st *miscore_get_link_info(struct sk_buff *skb)
{
	int i = 0;
	struct net_device *dev = skb->dev;

	if (!dev) {
		MISCORE_DEBUG("skb->dev is NULL\n");
		return NULL;
	}

	for (i = 0; i < MISCORE_LINK_MAX; i++) {
		if (dev->ifindex == miscore_link_info[i].network_para.if_index) {
			return &miscore_link_info[i];
		}
	}

	return NULL;
}

static inline bool is_uplink_retrans_skb(struct sock *sk, struct sk_buff *skb)
{
	struct tcp_sock *tp = tcp_sk(sk);
	struct tcphdr *tcph = tcp_hdr(skb);

	if (after(tp->snd_nxt, ntohl(tcph->seq))) {
		return true;
	}

	return false;
}

static void update_downlink_tcp_state(struct miscore_link_info_st *p_link_info,
		struct sock *sk, struct sk_buff *skb)
{
	struct tcp_sock *tp = tcp_sk(sk);
	struct tcphdr *tcph = tcp_hdr(skb);
	struct inet_connection_sock *icsk = inet_csk(sk);
	int downlink_tcp_pack_type = 0;

	if (after(tp->rcv_nxt, ntohl(tcph->seq))) {
		downlink_tcp_pack_type = DOWNLINK_PACK_TYPE_RETRANS;
	} else if (!RB_EMPTY_ROOT(&tp->out_of_order_queue) &&
		tp->rcv_nxt == ntohl(tcph->seq)) {
		if (after(tcp_jiffies32,
			icsk->icsk_ack.lrcvtime + msecs_to_jiffies(dl_ooo_very_bad_threshold))) {
			downlink_tcp_pack_type = DOWNLINK_PACK_TYPE_OOO_VERY_BAD;
		} else if (after(tcp_jiffies32,
			icsk->icsk_ack.lrcvtime + msecs_to_jiffies(dl_ooo_bad_threshold))) {
			downlink_tcp_pack_type = DOWNLINK_PACK_TYPE_OOO_BAD;
		} else if (after(tcp_jiffies32,
			icsk->icsk_ack.lrcvtime + msecs_to_jiffies(dl_ooo_normal_threshold))) {
			downlink_tcp_pack_type = DOWNLINK_PACK_TYPE_OOO_NORMAL;
		}
	}

	switch (downlink_tcp_pack_type) {
	case DOWNLINK_PACK_TYPE_RETRANS:
		p_link_info->network_para.downlink_tcp_retrans_packets++;
		p_link_info->network_para.downlink_tcp_retrans_bytes += skb->len;
		break;
	case DOWNLINK_PACK_TYPE_OOO_VERY_BAD:
		p_link_info->network_para.downlink_tcp_ooo_very_bad_packets++;
		p_link_info->network_para.downlink_tcp_lost_packets++;
		p_link_info->network_para.downlink_tcp_lost_bytes += skb->len;
		MISCORE_DEBUG("OOO1:seq=%u,cp_seq=%u,ack=%u,len=%d,rcv_nxt=%u,OOO1=%d,losts=%d,uid=%u\n",
			ntohl(tcph->seq), tp->copied_seq, ntohl(tcph->ack_seq), skb->len, tp->rcv_nxt,
			p_link_info->network_para.downlink_tcp_ooo_very_bad_packets,
			p_link_info->network_para.downlink_tcp_lost_packets, (u32)sk->sk_uid.val);
		break;
	case DOWNLINK_PACK_TYPE_OOO_BAD:
		p_link_info->network_para.downlink_tcp_ooo_bad_packets++;
		p_link_info->network_para.downlink_tcp_lost_packets++;
		p_link_info->network_para.downlink_tcp_lost_bytes += skb->len;
		MISCORE_DEBUG("OOO2:seq=%u,cp_seq=%u,ack=%u,len=%d,rcv_nxt=%u,OOO1=%d,losts=%d,uid=%u\n",
			ntohl(tcph->seq), tp->copied_seq, ntohl(tcph->ack_seq), skb->len, tp->rcv_nxt,
			p_link_info->network_para.downlink_tcp_ooo_bad_packets,
			p_link_info->network_para.downlink_tcp_lost_packets, (u32)sk->sk_uid.val);
		break;
	case DOWNLINK_PACK_TYPE_OOO_NORMAL:
		p_link_info->network_para.downlink_tcp_ooo_normal_packets++;
		p_link_info->network_para.downlink_tcp_lost_packets++;
		p_link_info->network_para.downlink_tcp_lost_bytes += skb->len;
		MISCORE_DEBUG("OOO3:seq=%u,cp_seq=%u,ack=%u,len=%d,rcv_nxt=%u,OOO1=%d,losts=%d,uid=%u\n",
			ntohl(tcph->seq), tp->copied_seq, ntohl(tcph->ack_seq), skb->len, tp->rcv_nxt,
			p_link_info->network_para.downlink_tcp_ooo_normal_packets,
			p_link_info->network_para.downlink_tcp_lost_packets, (u32)sk->sk_uid.val);
		break;
	default:
		p_link_info->network_para.downlink_tcp_normal_packets++;
		p_link_info->network_para.downlink_tcp_normal_bytes += skb->len;
		break;
	}
	return;
}

static void update_rtt(struct miscore_link_info_st *p_link_info, struct sock *sk)
{
	struct tcp_sock *tp = tcp_sk(sk);
	u32 srtt_us = tp->srtt_us >> 3;
	int old_rtt_us = p_link_info->network_para.rtt_us;
	int old_rtt_count = p_link_info->network_para.rtt_count;

	if (srtt_us == 0) {
		return;
	}

	if (old_rtt_count + 1 > 0) {
		p_link_info->network_para.rtt_us = (old_rtt_us * old_rtt_count + srtt_us) / (old_rtt_count + 1);
		p_link_info->network_para.rtt_count++;
	} else {
		p_link_info->network_para.rtt_count = 1;
	}
}

static void update_downlink_link_stat_v4(struct miscore_link_info_st *p_link_info,
		struct sock *sk, struct sk_buff *skb)
{
	struct iphdr *iph = ip_hdr(skb);
	struct tcphdr *tcph = NULL;

	if (!iph) {
		return;
	}

	if (!miscore_is_foreground_app(sk)) {
		p_link_info->network_para.downlink_background_packets++;
		p_link_info->network_para.downlink_background_bytes += skb->len;
		return;
	}

	if (iph->protocol == IPPROTO_TCP) {
		tcph = tcp_hdr(skb);
		if (!tcph) {
			return;
		}

		if (tcph->fin || tcph->rst) {
			return;
		}

		if (skb->len == iph->ihl * 4 + tcph->doff * 4) {
			return;
		}
		update_downlink_tcp_state(p_link_info, sk, skb);
	} else if (iph->protocol == IPPROTO_UDP) {
		p_link_info->network_para.downlink_udp_packets++;
		p_link_info->network_para.downlink_udp_bytes += skb->len;
		MISCORE_DEBUG("downlink_udp_packets=%d,downlink_udp_bytes=%d\n",
			p_link_info->network_para.downlink_udp_packets, p_link_info->network_para.downlink_udp_bytes);
	}

	return;
}

static void update_downlink_link_stat_v6(struct miscore_link_info_st *p_link_info,
		struct sock *sk, struct sk_buff *skb)
{
	struct ipv6hdr *ipv6h = ipv6_hdr(skb);
	struct tcphdr *tcph = NULL;

	if (!miscore_is_foreground_app(sk)) {
		p_link_info->network_para.downlink_background_packets++;
		p_link_info->network_para.downlink_background_bytes += skb->len;
		return;
	}

	if (ipv6h->nexthdr == IPPROTO_TCP) {
		tcph = tcp_hdr(skb);
		if (!tcph) {
			return;
		}

		if (tcph->fin || tcph->rst) {
			return;
		}

		if (ntohs(ipv6h->payload_len) <= tcph->doff * 4) {
			return;
		}
		update_downlink_tcp_state(p_link_info, sk, skb);
	} else if (ipv6h->nexthdr == IPPROTO_UDP) {
		p_link_info->network_para.downlink_udp_packets++;
		p_link_info->network_para.downlink_udp_bytes += skb->len;
		MISCORE_DEBUG("v6 downlink_udp_packets=%d,downlink_udp_bytes=%d\n",
			p_link_info->network_para.downlink_udp_packets, p_link_info->network_para.downlink_udp_bytes);
	}

	return;
}

static unsigned int miscore_input_hook4(void *priv, struct sk_buff *skb,
    const struct nf_hook_state *state)
{
	struct iphdr *iph = ip_hdr(skb);
	struct sock *sk = skb_to_full_sk(skb);
	struct miscore_link_info_st *p_link_info = NULL;
	bool is_sk_ref_hold = false;

	if (!atomic_read(&miscore_enable)) {
		return NF_ACCEPT;
	}

	if (!iph) {
		return NF_ACCEPT;
	}

	if (iph->protocol != IPPROTO_UDP && iph->protocol != IPPROTO_TCP) {
		return NF_ACCEPT;
	}

	if (iph->protocol == IPPROTO_UDP) {
		if (sk) {
			MISCORE_DEBUG("udp_sk:raddr=%pI4,laddr=%pI4,proto=%u,id=%d,len=%d,state=%d\n",
				&iph->daddr, &iph->saddr, iph->protocol, ntohs(iph->id), skb->len, sk->sk_state);
		} else {
			MISCORE_DEBUG("udp_no_sk:raddr=%pI4,laddr=%pI4,proto=%u,id=%d,len=%d\n",
				&iph->daddr, &iph->saddr, iph->protocol, ntohs(iph->id), skb->len);
			sk = udp_get_sock(skb);
			if (sk) {
				is_sk_ref_hold = true;
			}
		}
	}

	if (!sk) {
		return NF_ACCEPT;
	}

	if ((iph->protocol == IPPROTO_TCP) && (!sk_fullsock(sk))) {
		return NF_ACCEPT;
	}

	spin_lock_bh(&miscore_link_lock);
	p_link_info = miscore_get_link_info(skb);
	if (p_link_info) {
		update_downlink_link_stat_v4(p_link_info, sk, skb);
	}
	spin_unlock_bh(&miscore_link_lock);

	if (is_sk_ref_hold) {
		sock_put(sk);
	}

    return NF_ACCEPT;
}

static unsigned int miscore_input_hook6(void *priv, struct sk_buff *skb,
    const struct nf_hook_state *state)
{
	struct ipv6hdr *ipv6h = ipv6_hdr(skb);
	struct sock *sk = skb_to_full_sk(skb);
	struct miscore_link_info_st *p_link_info = NULL;
	bool is_sk_ref_hold = false;

	if (!atomic_read(&miscore_enable)) {
		return NF_ACCEPT;
	}

	if (!ipv6h) {
		return NF_ACCEPT;
	}

	if (ipv6h->nexthdr != IPPROTO_UDP && ipv6h->nexthdr != IPPROTO_TCP) {
		return NF_ACCEPT;
	}

	if (ipv6h->nexthdr == IPPROTO_UDP) {
		if (sk) {
			MISCORE_DEBUG("udp6_sk:raddr=%pI6c,laddr=%pI6c,proto=%u,len=%d,state=%d\n",
				&ipv6h->daddr, &ipv6h->saddr, ipv6h->nexthdr, skb->len, sk->sk_state);
		} else {
			MISCORE_DEBUG("udp6_no_sk:raddr=%pI6c,laddr=%pI6c,proto=%u,len=%d\n",
				&ipv6h->daddr, &ipv6h->saddr, ipv6h->nexthdr, skb->len);
			sk = udp6_get_sock(skb);
			if (sk) {
				is_sk_ref_hold = true;
			}
		}
	}

	if (!sk) {
		return NF_ACCEPT;
	}

	if ((ipv6h->nexthdr == IPPROTO_TCP) && !sk_fullsock(sk)) {
		return NF_ACCEPT;
	}

	spin_lock_bh(&miscore_link_lock);
	p_link_info = miscore_get_link_info(skb);
	if (p_link_info) {
		update_downlink_link_stat_v6(p_link_info, sk, skb);
	}
	spin_unlock_bh(&miscore_link_lock);

	if (is_sk_ref_hold) {
		sock_put(sk);
	}

    return NF_ACCEPT;
}

static void update_uplink_link_stat_v4(struct miscore_link_info_st *p_link_info,
		struct sock *sk, struct sk_buff *skb)
{
	struct iphdr *iph = ip_hdr(skb);
	struct tcphdr *tcph = NULL;

	if (!miscore_is_foreground_app(sk)) {
		p_link_info->network_para.uplink_background_packets++;
		p_link_info->network_para.uplink_background_bytes += skb->len;
		return;
	}

	if (iph->protocol == IPPROTO_TCP) {
		tcph = tcp_hdr(skb);
		if (!tcph) {
			return;
		}

		if (tcph->fin || tcph->rst) {
			return;
		}

		if (skb->len == iph->ihl * 4 + tcph->doff * 4) {
			return;
		}

		if (is_uplink_retrans_skb(sk, skb)) {
			p_link_info->network_para.uplink_tcp_retrans_packets++;
			p_link_info->network_para.uplink_tcp_retrans_bytes += skb->len;
			MISCORE_DEBUG("retrans:seq=%u,ack=%u,len=%d,snd_nxt=%u,retrans=%d,uid=%u\n",
				ntohl(tcph->seq), ntohl(tcph->ack_seq), skb->len, tcp_sk(sk)->snd_nxt,
				p_link_info->network_para.uplink_tcp_retrans_packets, (u32)sk->sk_uid.val);
		} else {
			p_link_info->network_para.uplink_tcp_normal_packets++;
			p_link_info->network_para.uplink_tcp_normal_bytes += skb->len;
		}
		update_rtt(p_link_info, sk);
	} else if (iph->protocol == IPPROTO_UDP) {
		p_link_info->network_para.uplink_udp_packets++;
		p_link_info->network_para.uplink_udp_bytes += skb->len;
		MISCORE_DEBUG("uplink_udp_packets=%d,uplink_udp_bytes=%d\n",
			p_link_info->network_para.uplink_udp_packets, p_link_info->network_para.uplink_udp_bytes);
	}

	return;
}

static void update_uplink_link_stat_v6(struct miscore_link_info_st *p_link_info,
		struct sock *sk, struct sk_buff *skb)
{
	struct ipv6hdr *ipv6h = ipv6_hdr(skb);
	struct tcphdr *tcph = NULL;

	if (!miscore_is_foreground_app(sk)) {
		p_link_info->network_para.uplink_background_packets++;
		p_link_info->network_para.uplink_background_bytes += skb->len;
		return;
	}

	if(ipv6h->nexthdr == IPPROTO_TCP) {
		tcph = tcp_hdr(skb);
		if (!tcph) {
			return;
		}

		if (tcph->fin || tcph->rst) {
			return;
		}

		if (ntohs(ipv6h->payload_len) <= tcph->doff * 4) {
			return;
		}
		if (is_uplink_retrans_skb(sk, skb)) {
			p_link_info->network_para.uplink_tcp_retrans_packets++;
			p_link_info->network_para.uplink_tcp_retrans_bytes += skb->len;
		} else {
			p_link_info->network_para.uplink_tcp_normal_packets++;
			p_link_info->network_para.uplink_tcp_normal_bytes += skb->len;
		}
		update_rtt(p_link_info, sk);
	} else if (ipv6h->nexthdr == IPPROTO_UDP) {
		p_link_info->network_para.uplink_udp_packets++;
		p_link_info->network_para.uplink_udp_bytes += skb->len;
		MISCORE_DEBUG("v6 uplink_udp_packets=%d,uplink_udp_bytes=%d\n",
			p_link_info->network_para.uplink_udp_packets, p_link_info->network_para.uplink_udp_bytes);
	}

	return;
}


static unsigned int miscore_postrouting_hook4(void *priv, struct sk_buff *skb,
    const struct nf_hook_state *state)
{
	struct iphdr *iph = ip_hdr(skb);
	struct sock *sk = skb_to_full_sk(skb);
	struct miscore_link_info_st *p_link_info = NULL;

	if (!atomic_read(&miscore_enable)) {
		return NF_ACCEPT;
	}

	if (!iph || !sk) {
		return NF_ACCEPT;
	}

	if (!sk_fullsock(sk)) {
		return NF_ACCEPT;
	}

	spin_lock_bh(&miscore_link_lock);
	p_link_info = miscore_get_link_info(skb);
	if (p_link_info) {
		update_uplink_link_stat_v4(p_link_info, sk, skb);
	}
	spin_unlock_bh(&miscore_link_lock);

    return NF_ACCEPT;
}

static unsigned int miscore_postrouting_hook6(void *priv, struct sk_buff *skb,
    const struct nf_hook_state *state)
{
	struct ipv6hdr *ipv6h = ipv6_hdr(skb);
	struct sock *sk = skb_to_full_sk(skb);
	struct miscore_link_info_st *p_link_info = NULL;

	if (!atomic_read(&miscore_enable)) {
		return NF_ACCEPT;
	}

	if (!ipv6h || !sk) {
		return NF_ACCEPT;
	}

	if (!sk_fullsock(sk)) {
		return NF_ACCEPT;
	}

	spin_lock_bh(&miscore_link_lock);
	p_link_info = miscore_get_link_info(skb);
	if (p_link_info) {
		update_uplink_link_stat_v6(p_link_info, sk, skb);
	}
	spin_unlock_bh(&miscore_link_lock);

    return NF_ACCEPT;
}

static struct nf_hook_ops miscore_hooks[] =
{
	{
		.hook = miscore_input_hook4,
		.pf = PF_INET,
		.hooknum = NF_INET_LOCAL_IN,
		.priority = NF_IP_PRI_FILTER + 1,
	},
	{
		.hook = miscore_postrouting_hook4,
		.pf = PF_INET,
		.hooknum = NF_INET_POST_ROUTING,
		.priority = NF_IP_PRI_FILTER - 1,
	},
	{
		.hook = miscore_input_hook6,
		.pf = PF_INET6,
		.hooknum = NF_INET_LOCAL_IN,
		.priority = NF_IP_PRI_FILTER + 1,
	},
	{
		.hook = miscore_postrouting_hook6,
		.pf = PF_INET6,
		.hooknum = NF_INET_POST_ROUTING,
		.priority = NF_IP_PRI_FILTER - 1,
	},
};

void miscore_handle_score_enable(struct nlattr *nla)
{
	if (nla->nla_len < (sizeof(struct nlattr) + sizeof(int))) {
		return;
	}

	atomic_set(&miscore_enable, nla_get_u32(nla));
	MISCORE_DEBUG("miscore_enable:%d\n", atomic_read(&miscore_enable));
	if (atomic_read(&miscore_enable)) {
		mod_timer(&miscore_timer, jiffies + msecs_to_jiffies(atomic_read(&miscore_period)));
	} else {
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
		timer_delete(&miscore_timer);
#else
		del_timer(&miscore_timer);
#endif
	}
	return;
}

void miscore_handle_foreground_app(struct nlattr *nla)
{
	int i = 0;
	int app_num = 0;
	int *p = NULL;

	if (nla->nla_len < (sizeof(struct nlattr) + sizeof(int))) {
		return;
	}

	app_num = nla_get_u32(nla);
	p = (int *)nla_data(nla);
	if (app_num > MAX_FOREGROUND_APP_NUM) {
		return;
	}

	spin_lock_bh(&miscore_app_lock);
	for (i = 0; i < app_num; i++) {
		miscore_foreground_app_info.app_uids[i] = p[i + 1];
		MISCORE_DEBUG("foreground_app uid:%d, i=%d\n", p[i+1], i);
	}
	miscore_foreground_app_info.app_num = app_num;
	spin_unlock_bh(&miscore_app_lock);
	MISCORE_DEBUG("update foreground_app finished, num=%d\n", app_num);
	return;
}

static void miscore_if_index_add(u32 if_index)
{
	int i = 0;
	int empty_index = -1;
	bool is_exist = false;
	struct net_device *dev = NULL;

	if (miscore_link_num >= MISCORE_LINK_MAX) {
		return;
	}

	for (i=0; i < MISCORE_LINK_MAX; i++) {
		if ((miscore_link_info[i].network_para.if_index == 0)
			&& (empty_index == -1)) {
			empty_index = i;
			continue;
		}

		if (miscore_link_info[i].network_para.if_index == if_index) {
			MISCORE_DEBUG("if_index:%d already exist, i=%d\n", if_index, i);
			is_exist = true;
			break;
		}
	}

	if (empty_index == -1 || is_exist) {
		MISCORE_DEBUG("if_index: err:empty_index=%d\n", empty_index);
		return;
	}

	dev = dev_get_by_index(&init_net, if_index);
	if (!dev) {
		MISCORE_DEBUG("dev_get_by_index err:%d\n", if_index);
		return;
	}

	miscore_link_info[empty_index].network_para.if_index = if_index;
	memcpy(miscore_link_info[empty_index].if_name, dev->name, strlen(dev->name) + 1);
	miscore_link_num++;
	MISCORE_INFO("link add,if_index=%u,name=%s,num=%u,index=%u\n",
		if_index, dev->name, miscore_link_num, empty_index);
	dev_put(dev);
	return;
}

static void miscore_if_index_del(u32 if_index)
{
	int i = 0;

	if (miscore_link_num == 0) {
		MISCORE_DEBUG("miscore_link_num reach 0\n");
		return;
	}

	for (i=0; i < MISCORE_LINK_MAX; i++) {
		if (miscore_link_info[i].network_para.if_index == if_index) {
			MISCORE_INFO("link del,if_index=%u,name=%s,num=%u\n",
				if_index, miscore_link_info[i].if_name, miscore_link_num);
			miscore_link_info[i].network_para.if_index = 0;
			miscore_link_info[i].if_name[0] = '\0';
			miscore_link_num--;
			break;
		}
	}
	return;
}

void miscore_handle_link_change(struct nlattr *nla)
{
	u32 if_index = 0;
	u32 add_flag = 0;
	int *p = NULL;

	if (nla->nla_len < (sizeof(struct nlattr) + sizeof(int))) {
		return;
	}
	p = (int *)nla_data(nla);
	if_index = p[0];
	add_flag = p[1];

	MISCORE_INFO("link_change,if_index=%u,add_flag=%u,link_num=%d\n",
		if_index, add_flag, miscore_link_num);
	spin_lock_bh(&miscore_link_lock);
	if (add_flag) {
		miscore_if_index_add(if_index);
	} else {
		miscore_if_index_del(if_index);
	}
	spin_unlock_bh(&miscore_link_lock);
	return;
}

void miscore_handle_period_change(struct nlattr *nla)
{
	if (nla->nla_len < (sizeof(struct nlattr) + sizeof(int))) {
		return;
	}

	atomic_set(&miscore_period, nla_get_u32(nla));
	return;
}

static void miscore_send_link_info(void)
{
	int i, len;
	char *p;
	char sendbuf[1024] = {0};
	int *p_link_num = (int*)sendbuf;

	spin_lock_bh(&miscore_link_lock);
	if (miscore_link_num == 0) {
		spin_unlock_bh(&miscore_link_lock);
		return;
	}
	*p_link_num = miscore_link_num;
	p = (char*)(sendbuf + sizeof(int));
	for (i = 0; i < MISCORE_LINK_MAX; i++) {
		if (miscore_link_info[i].network_para.if_index == 0) {
			continue;
		}

		memcpy(p, &miscore_link_info[i].network_para, sizeof(struct network_para_st));
		p = ((char*)p) + sizeof(struct network_para_st);
	}

	len = sizeof(struct network_para_st) * miscore_link_num + sizeof(int);
	spin_unlock_bh(&miscore_link_lock);
	miscore_nl_send_msg(sendbuf, len, MISCORE_CMD_REPORT_UL, MISSORE_ATTR_SCORE_REPORT);
}

static void miscore_refresh_link_info(void)
{
	int i = 0;
	int last_rtt_us = 0;
	int last_if_index = 0;

	spin_lock_bh(&miscore_link_lock);
	if (miscore_link_num == 0) {
		spin_unlock_bh(&miscore_link_lock);
		return;
	}

	for (i = 0; i < MISCORE_LINK_MAX; i++) {
		if (miscore_link_info[i].network_para.if_index == 0) {
			continue;
		}

		last_rtt_us = miscore_link_info[i].network_para.rtt_us;
		last_if_index = miscore_link_info[i].network_para.if_index;
		memset(&miscore_link_info[i], 0, sizeof(struct network_para_st));
		miscore_link_info[i].network_para.if_index = last_if_index;
		miscore_link_info[i].network_para.rtt_us = last_rtt_us;
	}
	spin_unlock_bh(&miscore_link_lock);

	return;
}

static void miscore_timer_func(struct timer_list *timer)
{
	if (atomic_read(&miscore_enable)) {
		miscore_send_link_info();
		miscore_refresh_link_info();
		if (atomic_read(&miscore_period) > 0) {
			mod_timer(&miscore_timer, jiffies + msecs_to_jiffies(atomic_read(&miscore_period)));
		}
	}
	return;
}

#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 11, 0)
static int proc_miscore_enable(struct ctl_table *table, int write,
				void *buffer, size_t *lenp, loff_t *ppos)
#else
static int proc_miscore_enable(const struct ctl_table *table, int write,
				void *buffer, size_t *lenp, loff_t *ppos)
#endif
{
	int ret;
	ret = proc_dointvec(table, write, buffer, lenp, ppos);
	if (ret) {
		return ret;
	}

	if (atomic_read(&miscore_enable) &&
		atomic_read(&miscore_period) > 0) {
		mod_timer(&miscore_timer, jiffies + msecs_to_jiffies(atomic_read(&miscore_period)));
	}
	return ret;
}

static struct ctl_table_header *miscore_sysctl_hdr = NULL;
static struct ctl_table miscore_sysctl_table[] = {
	{
		.procname	= "miscore_enable",
		.data		= &miscore_enable,
		.maxlen		= sizeof(int),
		.mode		= 0600,
		.proc_handler	= proc_miscore_enable,
	},
	{
		.procname	= "miscore_debug",
		.data		= &miscore_debug,
		.maxlen		= sizeof(int),
		.mode		= 0600,
		.proc_handler	= proc_dointvec,
	},
#if LINUX_VERSION_CODE < KERNEL_VERSION(6, 10, 0)
	{ /* sentinel */}
#endif
};

static int register_miscore_sysctl(void)
{
	if (!miscore_sysctl_hdr) {
		miscore_sysctl_hdr = register_net_sysctl(&init_net, "net/miscore", miscore_sysctl_table);
		if (!miscore_sysctl_hdr) {
			MISCORE_INFO("register_miscore_sysctl fail!\n");
			return -1;
		}
	}

	return 0;
}

static void unregister_miscore_sysctl(void)
{
	if (miscore_sysctl_hdr) {
		unregister_net_sysctl_table(miscore_sysctl_hdr);
	}
}

static int __init miscore_init(void)
{
	int ret = 0;

	spin_lock_init(&miscore_app_lock);
	spin_lock_init(&miscore_link_lock);
	ret = nf_register_net_hooks(&init_net, miscore_hooks, ARRAY_SIZE(miscore_hooks));
	if (ret) {
		MISCORE_INFO("%s register miscore_hooks err:%d\n", __func__, ret);
		return ret;
	}
	MISCORE_INFO("nf_register_net_hooks success\n");

	ret = miscore_nl_init();
	if (ret) {
		MISCORE_INFO("%s register miscore_nl_family err:%d\n", __func__, ret);
		nf_unregister_net_hooks(&init_net, miscore_hooks, ARRAY_SIZE(miscore_hooks));
		return ret;
	}
	MISCORE_INFO("miscore_nl_init success\n");
	ret = register_miscore_sysctl();
	if (ret) {
		MISCORE_INFO("%s register miscore_sysctl err:%d\n", __func__, ret);
		nf_unregister_net_hooks(&init_net, miscore_hooks, ARRAY_SIZE(miscore_hooks));
		miscore_nl_exit();
		return ret;
	}
	timer_setup(&miscore_timer, miscore_timer_func, 0);
	MISCORE_INFO("miscore_init success\n");
    return ret;
}

static void __exit miscore_exit(void)
{
	atomic_set(&miscore_enable, 0);
	nf_unregister_net_hooks(&init_net, miscore_hooks, ARRAY_SIZE(miscore_hooks));
#if (LINUX_VERSION_CODE >= KERNEL_VERSION(6, 18, 0))
	timer_delete_sync(&miscore_timer);
#else
	del_timer_sync(&miscore_timer);
#endif
	miscore_nl_exit();
	unregister_miscore_sysctl();
	return;
}

module_init(miscore_init);
module_exit(miscore_exit);
MODULE_LICENSE("GPL v2");
MODULE_AUTHOR("Wei Liu <liuwei91@xiaomi.com>");
MODULE_DESCRIPTION("module for xiaomi net score");