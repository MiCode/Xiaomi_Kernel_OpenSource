// SPDX-License-Identifier: SimPL-2.0
//set-time test
#include <time.h>
#include <stdio.h>
#include <unistd.h>
#include <stdlib.h>

#define CLOCK_REALTIME			0
#define CLOCK_MONOTONIC			1
#define CLOCK_PROCESS_CPUTIME_ID	2
#define CLOCK_THREAD_CPUTIME_ID		3
#define CLOCK_MONOTONIC_RAW		4
#define CLOCK_REALTIME_COARSE		5
#define CLOCK_MONOTONIC_COARSE		6
#define CLOCK_BOOTTIME			7
#define CLOCK_REALTIME_ALARM		8
#define CLOCK_BOOTTIME_ALARM		9
#define CLOCK_HWSPECIFIC		10
#define CLOCK_TAI			11
#define NR_CLOCKIDS			12

#define MILLENN 946684800	       //2000-01-01 00:00:00
#define NEWTIME  MILLENN
#define SLEEP_ONE_SECOND		1

static int clock_id;

static char *clockstring(int clockid)
{
	switch (clockid) {
	case CLOCK_REALTIME:
		return "CLOCK_REALTIME";
	case CLOCK_MONOTONIC:
		return "CLOCK_MONOTONIC";
	case CLOCK_PROCESS_CPUTIME_ID:
		return "CLOCK_PROCESS_CPUTIME_ID";
	case CLOCK_THREAD_CPUTIME_ID:
		return "CLOCK_THREAD_CPUTIME_ID";
	case CLOCK_MONOTONIC_RAW:
		return "CLOCK_MONOTONIC_RAW";
	case CLOCK_REALTIME_COARSE:
		return "CLOCK_REALTIME_COARSE";
	case CLOCK_MONOTONIC_COARSE:
		return "CLOCK_MONOTONIC_COARSE";
	case CLOCK_BOOTTIME:
		return "CLOCK_BOOTTIME";
	case CLOCK_REALTIME_ALARM:
		return "CLOCK_REALTIME_ALARM";
	case CLOCK_BOOTTIME_ALARM:
		return "CLOCK_BOOTTIME_ALARM";
	case CLOCK_TAI:
		return "CLOCK_TAI";
	};
	return "UNKNOWN_CLOCKID";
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


int main(void)
{
	struct timespec new_time;

	new_time.tv_sec = NEWTIME;
	new_time.tv_nsec = 0;

	struct timespec time_now;
	struct timespec res;
	int ret = 0;

	for (clock_id = 0; clock_id < NR_CLOCKIDS; clock_id++) {

		if ((clock_id == CLOCK_PROCESS_CPUTIME_ID) ||
				(clock_id == CLOCK_THREAD_CPUTIME_ID) ||
				(clock_id == CLOCK_MONOTONIC_RAW) ||
				(clock_id == CLOCK_REALTIME_COARSE) ||
				(clock_id == CLOCK_MONOTONIC_COARSE) ||
				(clock_id == CLOCK_HWSPECIFIC))
			continue;

		printf("---------------------------------------------------------\n");

		if (clock_gettime(clock_id, &time_now)) {
			printf("%s - clock_gettime unsupport\n", clockstring(clock_id));
			continue;
		}
		clock_getres(clock_id, &res);

		printf("%s - clock_gettime: tv_sec = %d, tv_nsec = %d\n",
		clockstring(clock_id), time_now.tv_sec, time_now.tv_nsec);
		printf("%s - clock_getres : tv_sec = %d, tv_nsec = %d\n",
		clockstring(clock_id), res.tv_sec, res.tv_nsec);

		if (clock_id == CLOCK_REALTIME) {
			printf("the wall time is:");
			fflush(stdout);
			system("date");
		}


		printf("set %s as newtime\n", clockstring(clock_id));
		if (clock_settime(clock_id, &new_time)) {
			printf("%s - clock_settime unsupport\n", clockstring(clock_id));
			continue;
		}

		clock_gettime(clock_id, &time_now);
		printf("%s - after set: tv_sec = %d, tv_nsec = %d\n",
		clockstring(clock_id), time_now.tv_sec, time_now.tv_nsec);

		if (clock_id == CLOCK_REALTIME) {
			printf("the wall time after set is:");
			fflush(stdout);
			system("date");
		}

		sleep_seconds();
		clock_gettime(clock_id, &time_now);
		printf("%s - after sleep: tv_sec = %d, tv_nsec = %d\n",
		clockstring(clock_id), time_now.tv_sec, time_now.tv_nsec);

		if (clock_id == CLOCK_REALTIME) {
			printf("the wall time after sleep is:");
			fflush(stdout);
			system("date");
		}
	}

	return 0;
}
