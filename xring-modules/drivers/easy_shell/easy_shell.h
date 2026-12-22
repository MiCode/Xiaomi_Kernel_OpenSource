/* SPDX-License-Identifier: GPL-2.0-or-later
 *
 * Copyright (C) 2025-2026 XiaoMi, Inc.
 */

#ifndef __EASY_SHELL_H_
#define __EASY_SHELL_H_

#define ES_TTY_MAJOR        221
#define ES_TTY_MINORS       1
#define ES_TTY_IOCTL_SIGN   0x4AFA0000
#define ES_TTY_IOCTL_CALL   0x4AFA0001
#define VALID_SIGN(tty_termios) (((unsigned int)ES_TTY_MAJOR<<24) | C_BAUD(tty_termios))
#define KPROBE_PRE_HANDLER(fname) static int __kprobes fname(struct kprobe *p, struct pt_regs *regs)

#define DBG_ECALL_VARIABLE              0x28465793
#define ESAY_SHELL_MAX_ARG_SIZE         1024

typedef struct shell_tty_call_arg {
	int sign_word;
	char *func_name;
	char *arg_str1;
	uint64_t output;
	union {
		uint64_t args[6];
		struct {
			uint64_t arg1;
			uint64_t arg2;
			long long arg3;
			long long arg4;
			long long arg5;
			long long arg6;
		};
	};
} shell_tty_call_arg, *p_shell_tty_call_arg;

typedef struct shell_tty_call_arg32 {
	int sign_word;
	int func_name;
	char *arg_str1;
	uint64_t output;
	union {
		uint64_t args[6];
		struct {
			uint64_t arg1;
			uint64_t arg2;
			long long arg3;
			long long arg4;
			long long arg5;
			long long arg6;
		};
	};
} shell_tty_call_arg32, *p_shell_tty_call_arg32;

typedef uint64_t (*call_ptr_with_str) (char *arg_str1, uint64_t arg1,
					long long arg2, long long arg3,
					long long arg4, long long arg5,
					long long arg6);
typedef uint64_t (*call_ptr) (uint64_t arg1, uint64_t arg2, long long arg3,
			       long long arg4, long long arg5, long long arg6);

static struct tty_driver *shell_tty_drv;
static struct tty_port shell_tty_port;
static uint64_t shell_call(char *func_name, char *arg_str1, uint64_t arg1,
			    long long arg2, long long arg3, long long arg4,
			    long long arg5, long long arg6);

#define REG_VIR_ADDR_MAP(phyAddr)        ioremap(phyAddr, sizeof(unsigned long))
#define REG_VIR_ADDR_UNMAP(virAddr)      iounmap(virAddr)

void easy_shell_test(void);
void lkup(char *func_name);
unsigned long long phymem_write_u32(phys_addr_t phy_addr, unsigned int value);
unsigned long long phymem_read(phys_addr_t phy_addr);
unsigned long long reg_write_u64(unsigned int pAddr, unsigned long value);
unsigned long long reg_write_u32(unsigned int pAddr, unsigned int value);
unsigned long long reg_write_u16(unsigned int pAddr, unsigned short value);
unsigned long long reg_write_u8(unsigned int pAddr, unsigned char value);
unsigned long long reg_read_u64(unsigned long pAddr);
unsigned int reg_read_u32(unsigned int pAddr);
unsigned short reg_read_u16(unsigned int pAddr);
unsigned char reg_read_u8(unsigned int pAddr);
unsigned long long write_u64(uintptr_t pAddr, unsigned long long value);
unsigned long long write_u32(uintptr_t pAddr, unsigned int value);
unsigned long long write_u16(uintptr_t pAddr, unsigned short value);
unsigned long long write_u8(uintptr_t pAddr, unsigned char value);
unsigned long long read_u64(uintptr_t pAddr);
unsigned int read_u32(uintptr_t pAddr);
unsigned short read_u16(uintptr_t pAddr);
unsigned char read_u8(uintptr_t pAddr);

#endif
