#ifndef __MINET_EXT_H__
#define __MINET_EXT_H__

struct symbol_entry {
	const char *name;		// symbol name
	unsigned long addr;		// symbol addr
	void **target;			// symbol pointer
};

enum kernel_symbols {
	SYM_REGISTER_BTF_KFUNC_ID_SET,
	SYM_MINMAX_RUNNING_MAX,
	SYM_TCP_CLEANUP_CONGESTION_CONTROL,
	SYM_TCP_INIT_CONGESTION_CONTROL,
	SYM_COUNT
};

extern struct symbol_entry symbol_table[SYM_COUNT];
extern int (*xm_register_btf_kfunc_id_set)(enum bpf_prog_type prog_type, const struct btf_kfunc_id_set *s);
extern u32 (*xm_minmax_running_max)(struct minmax *m, u32 win, u32 t, u32 meas);
extern void (*xm_tcp_cleanup_congestion_control)(struct sock *sk);
extern void (*xm_tcp_init_congestion_control)(struct sock *sk);

#endif /* __MI_NET_EXT_H__*/