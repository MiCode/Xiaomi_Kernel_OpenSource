// SPDX-License-Identifier:  GPL-2.0
#include <stdio.h>
#include <linux/i2c-dev.h>
#include <stdlib.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <errno.h>
#include <linux/i2c.h>
#include <sys/ioctl.h>
#include <string.h>

#define DEF_ADDR	(0x50)
#define DEF_REG		(0x0)

static int file;
static int adapter_nr = -1; /* probably dynamically determined */
static char filename[20];
static u_int8_t addr = DEF_ADDR;
static u_int8_t reg_addr = DEF_REG;

enum test_case {
	EXIT_TEST = 0,
	WR_TEST_STR,
	IOCTL_TEST,
	WR_TEST_INT
};

void usage(void)
{
	printf("======================================\n");
	printf("\t 1 - wr test   sting\n");
	printf("\t 2 - ioctl test\n");
	printf("\t 3 - wr test   int\n");
	printf("\t 0 - exit\n");
	printf("======================================\n");
}

void wr_test_int(void)
{
	u_int8_t buf[20], r_buf[20] = {0};
	int i = 0, ret;

	if (ioctl(file, I2C_SLAVE, addr) < 0) {
		printf("not this device\n");
		exit(1);
	}

	printf("will write 10 byte datas are:\n");
	for (i = 1; i <= 10; i++) {
		buf[i] = rand() % 100;
		printf("%d  ", buf[i]);
	}
	printf("\n");
	buf[0] = reg_addr;

	if (write(file, buf, 10) != 10)
		printf("write fails reg and data\n");

	if (write(file, buf, 1) != 1)
		printf("write fails reg\n");

	ret = read(file, r_buf, 10);

	printf("read bytes : %d\n", ret);
	if (ret != 10)
		printf("read fails\n");
	else {
		printf("read data is:\n");
		for (i = 0; i < 10; i++)
			printf("%d  ", r_buf[i]);

		printf("\n");
	}
}

void wr_test(void)
{
	u_int8_t buf[20] = "-1234567890-xiaomi", r_buf[20] = {0};
	int len, ret;

	if (ioctl(file, I2C_SLAVE, addr) < 0) {
		printf("not this device\n");
		exit(1);
	}

	len = strlen(buf);
	printf("will write data is: %s    len: %d\n", buf, len);
	buf[0] = reg_addr;

	if (write(file, buf, len) != len)
		printf("write fails reg and data\n");

	/* write reg address */
	if (write(file, buf, 1) != 1)
		printf("write fails reg\n");

	/* read data */
	ret = read(file, r_buf, len);
	if (ret != len)
		printf("read fails ---- %s  --- %d\n", r_buf, ret);
	else
		printf("read data is %s  --- %d\n", r_buf, ret);
}

void ioctl_test(void)
{
	int ret = 0;
	struct i2c_msg msg[3];
	unsigned char data[64] = "-huwei19-1234567890-huwei19", buf[64];
	struct i2c_rdwr_ioctl_data test;

	data[0] = reg_addr;

	msg[0].addr = addr;
	msg[0].flags = 0;
	msg[0].len = strlen(data);
	msg[0].buf = data;

	msg[1].addr = addr;
	msg[1].flags = 0;
	msg[1].len = 1;
	msg[1].buf = data;

	msg[2].addr = addr;
	msg[2].flags = I2C_M_RD;
	msg[2].len = strlen(data);
	msg[2].buf = (__u8 *)buf;

	test.msgs = msg;
	test.nmsgs = 3;

	ret = ioctl(file, I2C_RDWR, &test);

	if (ret < 0) {
		printf("ioctl error\n");
		exit(1);
	}
	printf("data read ok %d ----------- %s ----- %s\n", ret, msg[0].buf, msg[2].buf);
}

int main(int argc, char *argv[])
{
	int i = 1;

	adapter_nr = 0;
	snprintf(filename, 19, "/dev/i2c-%d", adapter_nr);
	file = open(filename, O_RDWR | O_NONBLOCK);
	if (file < 0) {
		printf("i2c dev open error\n");
		exit(1);
	}
	printf("iic dev open OK ----------- %d\n", file);

	while (1) {
		usage();
		scanf("%d", &i);
		switch (i) {
		case WR_TEST_STR:
			wr_test();
			break;
		case IOCTL_TEST:
			ioctl_test();
			break;
		case WR_TEST_INT:
			wr_test_int();
			break;
		case EXIT_TEST:
			printf("------------ exit\n");
			return 0;
		default:
			usage();
			break;
		}
	}
	return 0;
}
