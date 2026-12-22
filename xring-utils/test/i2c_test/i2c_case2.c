// SPDX-License-Identifier:  GPL-2.0
#include <stdio.h>
#include <stdbool.h>
#include <stdlib.h>
#include <unistd.h>
#include <fcntl.h>
#include <string.h>
#include <sys/ioctl.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <errno.h>
#include <linux/i2c.h>
#include <linux/i2c-dev.h>
#include <time.h>

static int file;
static char filename[20];

#define	R			(I2C_M_RD)
#define	W			(0)
#define	MAX_LEN		(1024 * 40)
#define DEF_ADDR	(0x50)
#define DEF_REG		(0x0)
#define DEF_REG_LEN	(1)
#define OP_MODE		(999)
#define W_R_LEN		(0)
#define DEF_FLG		(0)
#define DEF_NR		(0)  /* default i2c controller is i2c-0 */

struct option_t {
	int nr;
	__u16 addr;
	__u16 reg_addr;
	unsigned char rx_buf[MAX_LEN];
	unsigned char tx_buf[MAX_LEN];
	int reg_len;
	int mode;
	int loops;
	int rx_len;
	int tx_len;
	bool nostop;
	bool detect;
	__u16 flags;
};

void usage_show(void)
{
	printf("usage: i2c_case2 -n <BUS-nr> -a <addr>,<addr_len>");
	printf(" -o <reg_addr>,<reg_len> -w <tx_len or -r <rx_len>\n"
		"\n"
		"\t-n adapter nr i2c-n, default 'i2c-0'\n"
		"\t-o reg address, usage:\n"
		"\t    reg address: -a 0x1234,2  (2 byte)\n"
		"\t    reg address: -a 0x27,1    (1 byte)\n"
		"\t-a slave address, usage:\n"
		"\t    10 bit addr address: -a 0x1234,2 (2 byte)\n"
		"\t    8 bit addr address:  -a 0x27,1   ( 1byte)\n"
		"\t-w write mode, will write data len, usage:\n"
		"\t    -w 5 (will write 5 byte)\n"
		"\t-w read mode, will read data len, usage:\n"
		"\t    -r 5 (will read 5 byte)\n"
		"\t-h help info\n"
	);
}

int i2c_write(struct option_t *op)
{
	int ret;
	struct i2c_rdwr_ioctl_data rdwr;
	struct i2c_msg msgs[1];

	msgs[0].addr = op->addr;
	msgs[0].flags = (W | op->flags);
	msgs[0].len = op->tx_len + op->reg_len;
	msgs[0].buf = (__u8 *)op->tx_buf;

	rdwr.msgs = msgs;
	rdwr.nmsgs = 1;
	ret = ioctl(file, I2C_RDWR, &rdwr);

	return ret;
}

static int i2c_read(struct option_t *op)
{
	int i = 0;
	struct i2c_rdwr_ioctl_data rdwr;
	struct i2c_msg msgs[2];

	/**
	 * set reg address MSB
	 */
	for (i = 0; i < op->reg_len; i++)
		op->tx_buf[i] = (__u8)((op->reg_addr >> ((op->reg_len - i - 1) * 8)) & 0xFF);

	msgs[0].addr = op->addr;
	msgs[0].flags = (W | op->flags);
	msgs[0].len = (op->reg_len);
	msgs[0].buf = (__u8 *)op->tx_buf;

	msgs[1].addr = op->addr;
	msgs[1].flags = (R | op->flags);
	msgs[1].len = (op->rx_len);
	msgs[1].buf = (__u8 *)op->rx_buf;

	rdwr.msgs = msgs;
	rdwr.nmsgs = 2;
	i = ioctl(file, I2C_RDWR, &rdwr);

	return i;
}

/**
 * n ---- nr
 * a ---- slave addr  0x1234,2
 * o ---- reg addr  0x1234,2
 * w ---- write len
 * r ---- read len
 * d ---- detect
 */
static int parse_options(int argc, char **argv, struct option_t *op)
{
	int tmp;
	char *ptr;
	int ret = 0;

	if (argc == 1) {
		usage_show();
		return -EINVAL;
	}

	while (-1 != (tmp = getopt(argc, argv, "hn:a:o:r:w:d"))) {
		switch (tmp) {
		case 'n':  /* adapter nr */
			op->nr = strtol(optarg, NULL, 10);
			printf("nr----------%d\n", op->nr);
			break;
		case 'a':
			/**
			 * 10 bit addr address: -a 0x1234,2 (2 byte)
			 * 8 bit addr address:  -a 0x27,1   ( 1byte)
			 */
			ptr = strtok(optarg, ",");
			op->addr = strtol(ptr, NULL, 16);  /* 16 decimal */

			ptr = strtok(NULL, ",");
			if (ptr) {
				if (strtol(ptr, NULL, 10) == 2)
					op->flags = I2C_M_TEN;
				else
					op->flags = 0;

				printf("slave address is: 0x%x   addr_len:%d\n",
						op->reg_addr, op->flags);
			} else {
				return -EINVAL;
			}
			break;
		case 'o':
			/**
			 * reg address: -a 0x1234,2  (2 byte)
			 * reg address: -a 0x27,1    (1 byte)
			 */
			ptr = strtok(optarg, ",");
			op->reg_addr = strtol(ptr, NULL, 16);  /* 16 decimal */

			ptr = strtok(NULL, ",");
			if (ptr)
				op->reg_len = strtol(ptr, NULL, 10);
			printf("reg address is: 0x%x   reg_len:%d\n", op->reg_addr, op->reg_len);
			break;
		/* w write mode, will write data len */
		case 'w':
			op->tx_len = strtol(optarg, NULL, 10);
			op->mode = W;
			printf("op->tx_len-------------%d\n", op->tx_len);
			break;
		/* r read mode, will read data len */
		case 'r':
			op->rx_len = strtol(optarg, NULL, 10);
			op->mode = R;
			printf("op->rx_len-------------%d\n", op->rx_len);
			break;
		/* detect adapter */
		case 'd':
			op->detect = true;
			break;
		case 'h':
		/* -h or null args(default), show the usage */
		default:
			usage_show();
			ret = -EINVAL;
			break;
		}
	}
	return ret;
}

int main(int argc, char **argv)
{
	int i = 0, ret = 0;
	struct option_t *op = NULL;

	op = (struct option_t *)malloc(sizeof(struct option_t));
	if (!op)
		return -1;

	op->nr = DEF_NR;
	op->addr = DEF_ADDR;
	op->reg_addr = DEF_REG;
	op->reg_len = DEF_REG_LEN;  /* default reg addr len is 1 */
	op->flags = DEF_FLG; /* default flags is 0 */
	op->tx_len = W_R_LEN;
	op->rx_len = W_R_LEN;
	op->mode = OP_MODE; /* default not read or write */

	ret = parse_options(argc, argv, op);
	if (ret)
		return ret;

	snprintf(filename, 19, "/dev/i2c-%d", op->nr);
	file = open(filename, O_RDWR | O_NONBLOCK, 644);
	if (file < 0) {
		printf("Failed, open %s\n", filename);
		return -ENODEV;
	}

	if (op->mode == W) {
		printf("----------------witer mode !\n");
		/* printf("please input data:"); */
		srand((unsigned int)time(NULL));
		for (i = op->reg_len; i < (op->tx_len + op->reg_len); i++) {
			/* scanf("%c", &(op->tx_buf[i])); */
			op->tx_buf[i] = rand() % 255;
		}

		/* set reg address  MSB */
		for (i = 0; i < op->reg_len; i++)
			op->tx_buf[i] = (__u8)((op->reg_addr >> ((op->reg_len - i - 1) * 8)) & 0xFF);

		printf("will write reg_addr + data:\n");
		for (i = 0; i < (op->tx_len + op->reg_len); i++)
			printf("%d ", op->tx_buf[i]);

		printf("\n---------start write data now !\n");

		if (i2c_write(op) == op->tx_len)
			printf("tx OK !");

		printf("[W] i2c-%d addr:0x%02x, reg_addr:0x%x, len %d\n",
				op->nr, op->addr, op->reg_addr, op->tx_len);

	} else if (op->mode == R) {
		printf("----------------read mode !\n");

		if (i2c_read(op) == op->rx_len)
			printf("rx OK !\n");

		printf("rx data :");
		for (i = 0; i < op->rx_len; i++)
			printf("%d ", op->rx_buf[i]);

		printf("\n[R] i2c-%d addr:0x%02x, reg_addr:0x%x, len %d\n",
				op->nr, op->addr, op->reg_addr, op->rx_len);
	}

	close(file);
	return ret;
}

