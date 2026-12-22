// SPDX-License-Identifier: SimPL-2.0
/*
 *
 *for dw_apb_timer sfs testing
 *
 */
#include <stdio.h>
#include <unistd.h>
#include <sys/types.h>
#include <sys/stat.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_CHAR_COUNT		512
#define MAX_CLK_COUNT		30
#define SLEEP_ONE_SECOND		1

static char clocksource_list[10][30];

static int get_clocksources(char list[][MAX_CLK_COUNT])
{
	int fd, i;
	size_t size;
	char buf[MAX_CHAR_COUNT];
	char *head, *tmp;

	fd = open("/sys/devices/system/clocksource/clocksource0/available_clocksource", O_RDONLY);

	size = read(fd, buf, MAX_CHAR_COUNT);

	close(fd);

	for (i = 0; i < 10; i++)
		list[i][0] = '\0';

	head = buf;
	i = 0;
	while (head - buf < size) {
		/* Find the next space */
		for (tmp = head; *tmp != ' '; tmp++) {
			if (*tmp == '\n')
				break;
			if (*tmp == '\0')
				break;
		}
		*tmp = '\0';
		strcpy(list[i], head);
		head = tmp + 1;
		i++;
	}

	return i-1;
}


static int get_cur_clocksource(char *buf, size_t size)
{
	int fd;

	fd = open("/sys/devices/system/clocksource/clocksource0/current_clocksource", O_RDONLY);

	size = read(fd, buf, size);

	printf("current clocksource is:\n");

	fflush(stdout);

	system("cat /sys/devices/system/clocksource/clocksource0/current_clocksource");

	return 0;
}

static int change_clocksource(char *clocksource)
{
	int fd;
	ssize_t size;

	fd = open("/sys/devices/system/clocksource/clocksource0/current_clocksource", O_WRONLY);

	if (fd < 0)
		return -1;

	size = write(fd, clocksource, strlen(clocksource));

	if (size < 0)
		return -1;

	close(fd);
	return 0;
}

static void sleep_seconds(void)
{
	for (int i = 0; i < 6; i++) {
		sleep(SLEEP_ONE_SECOND);
		printf(".");
		fflush(stdout);
	}
	printf("\n");
}


int main(int argc, char **argv)
{
	char orig_clk[MAX_CHAR_COUNT];
	char current_clk[MAX_CHAR_COUNT];
	size_t size;
	int count;
	int i, opt, which;
	bool switch_everyone = false;
	bool switch_to = false;

	while ((opt = getopt(argc, argv, "sn:")) != -1) {
		switch (opt) {
		case 's':
			switch_everyone = true;
			break;
		case 'n':
			switch_to = true;
			which = atoi(optarg);
			break;
		default:
			printf("optional arguments: %s [-s] [-n <number>]\n", argv[0]);
			printf("	-s: switch to every available_clocksource\n");
			printf("	-n: the nth available_clocksource to switch\n");
		}
	}

	get_cur_clocksource(orig_clk, MAX_CHAR_COUNT);

	count = get_clocksources(clocksource_list);
	printf("available clocksource is:\n");
	for (i = 0; i < count; i++)
		printf("%s\n", clocksource_list[i]);

	if (switch_everyone) {
		printf("switch to every available clocksource and sleep seconds\n");

		for (i = 0; i < count; i++) {
			sleep_seconds();
			change_clocksource(clocksource_list[i]);
			sleep_seconds();
			get_cur_clocksource(current_clk, MAX_CHAR_COUNT);
		}

		sleep_seconds();
		change_clocksource(orig_clk);
		sleep_seconds();
		get_cur_clocksource(current_clk, MAX_CHAR_COUNT);
	}

	if (switch_to) {
		sleep_seconds();
		change_clocksource(clocksource_list[which-1]);
		sleep_seconds();
		get_cur_clocksource(current_clk, MAX_CHAR_COUNT);
	}


	return 0;
}
