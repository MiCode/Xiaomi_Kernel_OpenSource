// SPDX-License-Identifier: GPL-2.0-only
#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <linux/rtc.h>
#include <sys/ioctl.h>
#include <sys/time.h>
#include <time.h>
#include <unistd.h>

#define ORIGINAL_YEAR 1900
#define ORIGINAL_MONTH 1

void rtc_set_time(int fd, int year, int month, int day, int hour, int min, int sec)
{
	struct rtc_time rtc_tm;

	rtc_tm.tm_year = year - ORIGINAL_YEAR;
	rtc_tm.tm_mon = month - ORIGINAL_MONTH;
	rtc_tm.tm_mday = day;
	rtc_tm.tm_hour = hour;
	rtc_tm.tm_min = min;
	rtc_tm.tm_sec = sec;
	ioctl(fd, RTC_SET_TIME, &rtc_tm);
	printf("\nrtc set time success!\n");
}

void rtc_read_time(int fd)
{
	struct rtc_time rtc_tm;

	ioctl(fd, RTC_RD_TIME, &rtc_tm);
	printf("\nCurrent RTC date/time is %02d/%02d/%02d %02d:%02d:%02d.\n",
	rtc_tm.tm_mday, rtc_tm.tm_mon + ORIGINAL_MONTH, rtc_tm.tm_year + ORIGINAL_YEAR,
	rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);
}

void rtc_set_alarm_time(int fd, int year, int month, int day, int hour, int min, int sec)
{
	struct rtc_time rtc_tm;

	rtc_tm.tm_year = year - ORIGINAL_YEAR;
	rtc_tm.tm_mon = month - ORIGINAL_MONTH;
	rtc_tm.tm_mday = day;
	rtc_tm.tm_hour = hour;
	rtc_tm.tm_min = min;
	rtc_tm.tm_sec = sec;
	ioctl(fd, RTC_AIE_ON, &rtc_tm);
	ioctl(fd, RTC_ALM_SET, &rtc_tm);
	printf("\nrtc set alarm time success!\n");
}

void rtc_read_alarm_time(int fd)
{
	struct rtc_time rtc_tm;

	ioctl(fd, RTC_ALM_READ, &rtc_tm);
	printf("alarm time is : %02d/%02d/%02d %02d:%02d:%02d.\n",
	rtc_tm.tm_mday, rtc_tm.tm_mon + ORIGINAL_MONTH, rtc_tm.tm_year + ORIGINAL_YEAR,
	rtc_tm.tm_hour, rtc_tm.tm_min, rtc_tm.tm_sec);
}

void rtc_set_wakeup_alarm_time(int fd, int year, int month, int day, int hour, int min, int sec)
{
	struct rtc_wkalrm alarm = { 0 };

	alarm.enabled = 1;
	alarm.time.tm_year = year - ORIGINAL_YEAR;
	alarm.time.tm_mon = month - ORIGINAL_MONTH;
	alarm.time.tm_mday = day;
	alarm.time.tm_hour = hour;
	alarm.time.tm_min = min;
	alarm.time.tm_sec = sec;
	ioctl(fd, RTC_WKALM_SET, &alarm);
	printf("\nrtc set wake upalarm time success!\n");
}

void rtc_read_wakeup_alarm_time(int fd)
{
	struct rtc_wkalrm alarm = { 0 };

	ioctl(fd, RTC_WKALM_RD, &alarm);
	printf("\nAlarm wakeup time now set to %02d/%02d/%02d %02d:%02d:%02d\n",
	alarm.time.tm_mday, alarm.time.tm_mon + ORIGINAL_MONTH,
	alarm.time.tm_year + ORIGINAL_YEAR, alarm.time.tm_hour,
	alarm.time.tm_min, alarm.time.tm_sec);
}

int main(int argc, char **argv)
{
	if (argc < 3 || argc > 9) {
		printf("optional arguments: %s  /dev/rtc(n) [s <number>] [r] [a <number>] [p] [w <number>] [t]\n", argv[0]);
		return -1;

	} else {
		printf("\nstart rtc testing:\n");
	}
	char *rtc_file = argv[1];
	int fd = open(rtc_file, O_RDONLY);

	switch (*argv[2]) {
	case 's':
		if (argc != 9) {
			printf("\n Insufficient number of parameters!\n");
			return -1;
		}
		rtc_set_time(fd, atoi(argv[3]), atoi(argv[4]), atoi(argv[5]), atoi(argv[6]), atoi(argv[7]), atoi(argv[8]));
		break;
	case 'r':
		rtc_read_time(fd);
		break;
	case 'a':
		if (argc != 9) {
			printf("\n Insufficient number of parameters!\n");
			return -1;
		}
		rtc_set_alarm_time(fd, atoi(argv[3]), atoi(argv[4]), atoi(argv[5]), atoi(argv[6]), atoi(argv[7]), atoi(argv[8]));
		break;
	case 'p':
		rtc_read_alarm_time(fd);
		break;
	case 'w':
		if (argc != 9) {
			printf("\n Insufficient number of parameters!\n");
			return -1;
		}
		rtc_set_wakeup_alarm_time(fd, atoi(argv[3]), atoi(argv[4]), atoi(argv[5]), atoi(argv[6]), atoi(argv[7]), atoi(argv[8]));
		break;
	case 't':
		rtc_read_wakeup_alarm_time(fd);
		break;
	default:
		printf("optional arguments: %s  /dev/rtc(n) [-s <number>] [-r] [-a <number>] [-p] [-w <number>] [-t]\n", argv[0]);
		printf("	s: Set the RTC time\n");
		printf("	r: Time to read RTC\n");
		printf("	a: Set the RTC alarm\n");
		printf("	p: Read the RTC alarm time\n");
		printf("	w: Set the RTC shutdown alarm time\n");
		printf("	t: Read the RTC shutdown alarm time\n");
		break;
	}
	close(fd);
	return 0;
}
