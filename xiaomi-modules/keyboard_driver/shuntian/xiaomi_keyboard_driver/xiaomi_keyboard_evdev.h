#ifndef _XIAOMI_KEYBOARD_EVDEV_H_
#define _XIAOMI_KEYBOARD_EVDEV_H_


#include <linux/kernel.h>
#include <linux/init.h>
#include <linux/slab.h>
#include <linux/input.h>
#include <linux/time.h>
#include <linux/sysfs.h>
#include <linux/rtc.h>
#include <linux/version.h>
#include <linux/proc_fs.h>
#include <linux/seq_file.h>
#include "xiaomi_keyboard.h"
#include "xiaomi_touchpad.h"
#include "xiaomi_keypad.h"

extern int xiaomi_keyboard_evdev_init(struct xiaomi_keyboard_pdata *pdata);
extern void xiaomi_keyboard_evdev_exit(struct xiaomi_keyboard_pdata *pdata);

extern const struct seq_operations last_keypad_events_seq_ops;

#endif
