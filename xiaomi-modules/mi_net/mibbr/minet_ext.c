#include <linux/module.h>
#include <linux/skbuff.h>
#include <linux/string.h>
#include <linux/netfilter.h>
#include <linux/netfilter_ipv4.h>
#include <linux/ip.h>
#include <linux/ipv6.h>
#include <linux/tcp.h>
#include <net/tcp.h>
#include <net/inet_sock.h>
#include <linux/kprobes.h>
#include "tcp_mibbr.h"
#include "mibbr_config.h"
#include "minet_ext.h"

// kprobe start
unsigned long (*xm_kallsyms_lookup_name)(const char *name);

static struct kprobe kprobe_kallsyms_lookup_name = {
    .symbol_name = "kallsyms_lookup_name"
};

struct symbol_entry symbol_table[] = {
	[SYM_REGISTER_BTF_KFUNC_ID_SET] = {"register_btf_kfunc_id_set", 0, (void**)&xm_register_btf_kfunc_id_set},
	[SYM_MINMAX_RUNNING_MAX] = {"minmax_running_max", 0, (void**)&xm_minmax_running_max},
	[SYM_TCP_CLEANUP_CONGESTION_CONTROL] = {"tcp_cleanup_congestion_control", 0, (void**)&xm_tcp_cleanup_congestion_control},
	[SYM_TCP_INIT_CONGESTION_CONTROL] = {"tcp_init_congestion_control", 0, (void**)&xm_tcp_init_congestion_control},
};

int (*xm_register_btf_kfunc_id_set)(enum bpf_prog_type prog_type, const struct btf_kfunc_id_set *s);
u32 (*xm_minmax_running_max)(struct minmax *m, u32 win, u32 t, u32 meas);
void (*xm_tcp_cleanup_congestion_control)(struct sock *sk);
void (*xm_tcp_init_congestion_control)(struct sock *sk);

static int noop_pre_handler(struct kprobe* p, struct pt_regs *regs)
{
	return 0;
}

static int xiaomi_init_symbol(void)
{
	int ret = 0;
	kprobe_kallsyms_lookup_name.pre_handler = noop_pre_handler;
	ret = register_kprobe(&kprobe_kallsyms_lookup_name);
	if (ret < 0) {
		printk("mibbr:symbol register_kprobe failed!\n");
		return -EINVAL;
	}

	printk("symbol register_kprobe successfully!\n");
	xm_kallsyms_lookup_name = (void *)kprobe_kallsyms_lookup_name.addr;
	unregister_kprobe(&kprobe_kallsyms_lookup_name);

	printk("mibbr:xm_kallsyms_lookup_name is %p\n", xm_kallsyms_lookup_name);

	if (!xm_kallsyms_lookup_name) {
		printk("mibbr:xm_kallsyms_lookup_name get failed!\n");
		return -EINVAL;
	}

	return 0;
}

static int xiaomi_get_opt_symbol(void)
{
	enum kernel_symbols sym;
	for (sym = 0; sym < SYM_COUNT; sym++) {
		struct symbol_entry *ent = &symbol_table[sym];

		ent->addr = xm_kallsyms_lookup_name(ent->name);
		if (!ent->addr) {
			printk("mibbr:Symbol %s not found\n", symbol_table[sym].name);
			return -ENOENT;
		}
		*ent->target = (void *)ent->addr;
		printk("mibbr:Symbol %s => %p\n", ent->name, (void *)ent->addr);
	}

	return 0;
}
// kprobe end

static bool is_mibbr_already_set(struct sock *sk) {
	struct inet_connection_sock *icsk = inet_csk(sk);
	const struct tcp_congestion_ops *cc = icsk->icsk_ca_ops;

	if(cc && (strncmp(cc->name, MIBBR, sizeof(MIBBR)) == 0)) {
		return true;
	}

	return false;
}

static void check_and_set_mibbr(struct sock *sk, struct sk_buff *skb)
{
	int ret;
	struct inet_connection_sock *icsk = inet_csk(sk);
	struct tcp_sock *tp = tcp_sk(sk);
	struct tcphdr *tcph = NULL;

	if((sk->sk_state != TCP_ESTABLISHED)
		&& (sk->sk_state != TCP_SYN_SENT)) {
		return;
	}

	if (skb) {
		tcph = tcp_hdr(skb);
	}
	if (is_trace_id(sk->sk_uid.val) && tcph) {
		printk("bbr_tx:sk=%p,appl=%u,ca_state=%u,sp=%u,dp=%u,seq=%u,aseq=%u,len=%u,una=%u,nxt=%u,wseq=%u,cwnd=%u,inflight=%u,srtt=%u,pacing=%lu,wmalloc=%u",
			sk, tp->rate_app_limited, icsk->icsk_ca_state, ntohs(tcph->source), ntohs(tcph->dest), ntohl(tcph->seq),
			ntohl(tcph->ack_seq), skb->len, tp->snd_una, tp->snd_nxt, tp->write_seq, tp->snd_cwnd,
			tcp_packets_in_flight(tp), tp->srtt_us>>3, sk->sk_pacing_rate, refcount_read(&sk->sk_wmem_alloc));
	}

	if (!is_mibbr_white_app(sk->sk_uid.val)) {
		return;
	}

	if (is_mibbr_already_set(sk)) {
		return;
	}
	printk("mibbr:to first set mibbr,uid=%d,sk=%p\n", sk->sk_uid.val, sk);

	ret = xm_set_mibbr(sk);
	if (!ret) {
		printk("mibbr:set cc success,uid=%d,sk=%p\n", sk->sk_uid.val, sk);
	}else {
		printk("mibbr:set cc fail,uid=%d,sk=%p, ret=%d\n", sk->sk_uid.val, sk, ret);
	}

	return;
}

static unsigned int minet_ext_output_hook4(void *priv,
                                 struct sk_buff *skb,
                                 const struct nf_hook_state *state)
{
	struct iphdr *iph = ip_hdr(skb);
	struct sock *sk = skb->sk;

	if (!iph || (iph->protocol != NEXTHDR_TCP) || !sk) {
		return NF_ACCEPT;
	}

	check_and_set_mibbr(sk, skb);

	return NF_ACCEPT;
}

static unsigned int minet_ext_output_hook6(void *priv,
                                 struct sk_buff *skb,
                                 const struct nf_hook_state *state)
{
	struct ipv6hdr *ipv6h = ipv6_hdr(skb);
	struct sock *sk = skb->sk;

	if (!ipv6h || (ipv6h->nexthdr != IPPROTO_TCP) || !sk) {
		return NF_ACCEPT;
	}

	check_and_set_mibbr(sk, NULL);

	return NF_ACCEPT;
}

static struct nf_hook_ops minet_ext_ops[] __read_mostly =
{
    {
        .hook       = minet_ext_output_hook4,
        .pf         = NFPROTO_IPV4,
        .hooknum    = NF_INET_LOCAL_OUT,
        .priority   = NF_IP_PRI_FILTER + 1,
    },
    {
        .hook       = minet_ext_output_hook6,
        .pf         = NFPROTO_IPV6 ,
        .hooknum    = NF_INET_LOCAL_OUT,
        .priority   = NF_IP_PRI_FILTER + 1,
    },
};

static int __init minet_ext_init(void)
{
	int ret;

	ret = xiaomi_init_symbol();
	if (ret) {
		printk("mi_bbr:xiaomi_init_symbol fail!");
		return ret;
	}

	ret = xiaomi_get_opt_symbol();
	if (ret) {
		printk("xiaomi_get_opt_symbol fail!");
		return ret;
	}

	ret = bbr_config_init();
	if (ret < 0) {
		printk("mi_bbr:init_bbr_config_file fail!");
		return ret;
	}

	ret = nf_register_net_hooks(&init_net, minet_ext_ops, ARRAY_SIZE(minet_ext_ops));
	if (ret < 0) {
		printk("nf_register_net_hooks fail:ret=%d\n", ret);
		mibbr_config_exit();
		return ret;
	}

	ret = mibbr_register();
	if (ret < 0) {
		nf_unregister_net_hooks(&init_net, minet_ext_ops, ARRAY_SIZE(minet_ext_ops));
		mibbr_config_exit();
	}

	return ret;
}

static void __exit minet_ext_exit(void)
{
	nf_unregister_net_hooks(&init_net, minet_ext_ops, ARRAY_SIZE(minet_ext_ops));
	mibbr_unregister();
	mibbr_config_exit();
}

module_init(minet_ext_init);
module_exit(minet_ext_exit);

MODULE_LICENSE("Dual BSD/GPL");
MODULE_DESCRIPTION("xiaomi kernel network extension");