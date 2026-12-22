CROSS_COMPILE := aarch64-none-linux-gnu-

app:
	$(CROSS_COMPILE)gcc clocksource-switch.c -o clocksource-switch -lrt
	$(CROSS_COMPILE)gcc set-timer-lat.c -o set-timer-lat -lrt
	$(CROSS_COMPILE)gcc clock-settime.c -o clock-settime -lrt


clear:
	rm -fv clocksource-switch set-timer-lat clock-settime