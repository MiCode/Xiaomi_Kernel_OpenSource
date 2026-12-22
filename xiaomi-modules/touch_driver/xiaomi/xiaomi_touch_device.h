#ifndef __XIAOMI_TOUCH_DEVICE_H__
#define __XIAOMI_TOUCH_DEVICE_H__
#include <linux/types.h>
typedef enum {
	ACTION_DOWN = 0,
	ACTION_MOVE = 1,
	ACTION_UP = 2,
	ACTION_HOVER = 3,
} point_action_t;

typedef enum {
	INPUT_STYLE_FINGER = 0,
	INPUT_STYLE_STYLUS = 1,
	INPUT_STYLE_INVALID,
} input_style_t;

typedef enum {
	FINGER_SLOT = 0,
	FINGER_MAJOR = 1,
	FINGER_MINOR = 2,
#if defined(TOUCH_SENSORHUB_SUPPORT)
	MAX_FINGER_POINT_PROP = 5,
#else
	MAX_FINGER_POINT_PROP = 10
#endif
} finger_point_prop_t;

typedef enum {
	STYLUS_SLOT = 0,
	STYLUS_TILT_X = 1,
	STYLUS_TILT_Y = 2,
	STYLUS_DISTANCE = 3,
	STYLUS_PRESSURE = 4,
#if defined(TOUCH_SENSORHUB_SUPPORT)
	MAX_STYLUS_POINT_PROP = 5,
#else
	MAX_STYLUS_POINT_PROP = 10
#endif
} stylus_point_prop_t;

typedef struct hal_report_piont {
	input_style_t input_style;
	union {
		struct {
			s32 x;
			s32 y;
			s32 prop[MAX_FINGER_POINT_PROP];
			point_action_t point_action;
		} finger;

		struct {
			s32 x;
			s32 y;
			s32 prop[MAX_STYLUS_POINT_PROP];
			point_action_t point_action;
		} stylus;
	};
} hal_report_piont_t;
#define MAX_REPORT_POINT_COUNT 10

/* export for other module and xiaomi_touch module */
int report_touch_event(s8 touch_id, u8 event_count);
int report_touch_event_ipc(s8 touch_id, u8 event_count, void *data);
int report_gesture_event_ipc(s8 touch_id, u8 gesture_type);
#endif  /* __XIAOMI_TOUCH_DEVICE_H__ */
