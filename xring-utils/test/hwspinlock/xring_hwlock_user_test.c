/*
 *Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <stdio.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <unistd.h>
#include <sys/ioctl.h>
#include <stdlib.h>

#define HWLOCK_TRYLOCK _IOW('L', 0, int)
#define HWLOCK_LOCK_TIMEOUT _IOW('L', 1, int)
#define HWLOCK_UNLOCK _IOW('L', 2, int)

#define TRYLOCK 1
#define TIMEOUT 2
#define UNLOCK  3

#define DEFAULT_LOCK_ID 1

void describe_hwspinlock(void)
{
	printf("	-m: the test mode:\n"
		"		<1>:hwspin_trylock\n"
		"		<2>:hwspin_lock_timeout\n"
		"		<3>:hwspin_unlock\n");
	printf("	-l: the lock id to test(default: 1 (0..71)\n");
	printf("Should **never** unlock a hwspinlock which is already unlocked"
		"(there is no protection against this)!!!\n");
}

int main(int argc, char *argv[])
{
	int fd;
	int opt;
	int mode = 0;
	int lock_id = DEFAULT_LOCK_ID;

	fd = open("/dev/xring_hwspinlock_test",O_RDWR);
	if(fd < 0) {
		perror("open error \n");
		return fd;
	}

	while ((opt = getopt(argc, argv, "m:l:")) != -1) {
		switch (opt) {
		case 'm':
			mode = atoi(optarg);
			break;
		case 'l':
			lock_id = atoi(optarg);
			break;
		default:
			printf("optional arguments: %s [-m <number>] [-l <number>]\n", argv[0]);
			describe_hwspinlock();
			break;
		}
	}

	if (lock_id < 0 || lock_id > 71) {
		perror("invalid lock id \n");
		lock_id = DEFAULT_LOCK_ID;
	}

	switch (mode) {
	case TRYLOCK:
		ioctl(fd, HWLOCK_TRYLOCK, lock_id);
		break;
	case TIMEOUT:
		ioctl(fd, HWLOCK_LOCK_TIMEOUT, lock_id);
		break;
	case UNLOCK:
		ioctl(fd, HWLOCK_UNLOCK, lock_id);
		break;
	default:
		break;
	}

	close(fd);
	return 0;
}
