// SPDX-License-Identifier: GPL-2.0
#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <errno.h>
#include <sys/msg.h>
#include <fcntl.h>

#include "kselftest.h"

#define _GNU_SOURCE

int main(int argc, char **argv)
{
	int msg, pid, err;
	//struct msgque_data msgque;
	int fd, ret, id, i;
	char buf[32];

	if (getuid() != 0)
		return ksft_exit_skip(
				"Please run the test as root - Exiting.\n");

	fd = open("/dev/pl320_client", O_WRONLY);

	err = write(fd, buf, strlen(buf));
	if (err) {
		printf("Failed to send message: %d\n", err);
		goto err_out;
	}

	return ksft_exit_pass();

err_out:
	return ksft_exit_fail();
}
