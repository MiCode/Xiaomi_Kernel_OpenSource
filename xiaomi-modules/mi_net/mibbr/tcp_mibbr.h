#ifndef __TCP_MIBBR_H__
#define __TCP_MIBBR_H__

#define MIBBR "mibbr"

int mibbr_register(void);
void mibbr_unregister(void);
extern int xm_set_mibbr(struct sock *sk);
extern int is_trace_id(int uid);

#endif /* __TCP_MIBBR_H__*/