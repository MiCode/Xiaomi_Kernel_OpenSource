/* SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note */

#ifndef UAPI_XRISP_H
#define UAPI_XRISP_H

#include <linux/ioctl.h>
#include <linux/media.h>
#include <linux/types.h>

#define XRISP_DEVICE_TYPE_BASE  (MEDIA_ENT_F_OLD_BASE + 500)
#define XRISP_VIDEO_DEVICE_TYPE (XRISP_DEVICE_TYPE_BASE + 1)

#define FENCE_SYNC_V4L_EVENT_TYPE       (V4L2_EVENT_PRIVATE_START + 1)
#define RING_CAMERA_V4L2_EVENT_TYPE     (V4L2_EVENT_PRIVATE_START + 2)
#define RING_SYSFS_V4L2_EVENT_TYPE      (V4L2_EVENT_PRIVATE_START + 3)
#define RING_CAMERA_V4L2_RPC_EVENT_TYPE (V4L2_EVENT_PRIVATE_START + 4)

#define FENCE_SYNC_V4L_EVENT_ID    (0)
#define ISP_MSG_V4L2_EVENT_ID      (1)
#define ISP_WATCHDOG_V4L2_EVENT_ID (2)
#define ISP_SYSFS_V4L2_EVENT_ID    (3)

#define XRING_CMD_NR            (0x99)
#define XRING_INIT              _IOWR('X', XRING_CMD_NR, struct xrisp_control_arg)
#define XRING_FENCE             _IOWR('X', XRING_CMD_NR + 1, struct xrisp_control_arg)
#define XRING_IOC_CBM_BUF       _IOWR('X', XRING_CMD_NR + 2, struct xrisp_control_arg)
#define XRING_IOC_CAMERA_CMD    _IOWR('X', XRING_CMD_NR + 3, struct xrisp_control_arg)
#define XRING_IOCTL_CAM_TOF     _IOWR('X', XRING_CMD_NR + 4, struct xrisp_control_arg)
#define XRING_IOC_CAM_MODULE    _IOWR('X', XRING_CMD_NR + 5, struct xrisp_control_arg)
#define XRING_IOCTL_CAM_IPCM    _IOWR('X', XRING_CMD_NR + 6, struct xrisp_control_arg)
#define XRING_IOCTL_REMOTE_PROC _IOWR('X', XRING_CMD_NR + 7, struct xrisp_control_arg)
#define XRING_IOCTL_COMMON_SET  _IOWR('X', XRING_CMD_NR + 8, struct xrisp_control_arg)
#define XRING_IOCTL_CAM_SERDES  _IOWR('X', XRING_CMD_NR + 9, struct xrisp_control_arg)

#define FENCE_STATE_UNCREATE         (0)
#define FENCE_STATE_CREATE_SUCCESS   (1)
#define FENCE_STATE_SIGNALED_SUCCESS (2)
#define FENCE_STATE_SIGNALED_ERROR   (3)
#define FENCE_STATE_SIGNALED_FLUSH   (4)

#define FENCE_SYNC_EVENT_START       (0)
#define FENCE_SYNC_EVENT_SUCCESS     (FENCE_SYNC_EVENT_START + 1)
#define FENCE_SYNC_EVENT_FLUSH       (FENCE_SYNC_EVENT_START + 2)
#define FENCE_SYNC_EVENT_STOP        (FENCE_SYNC_EVENT_START + 3)
#define FENCE_SYNC_REG_PAYLOAD_EVENT (FENCE_SYNC_EVENT_START + 4)
#define FENCE_SYNC_SIGNAL_EVENT      (FENCE_SYNC_EVENT_START + 5)
#define FENCE_SYNC_RELEASE_EVENT     (FENCE_SYNC_EVENT_START + 6)

#define CAM_BUF_HW_READ_ONLY           (1UL << 0)
#define CAM_BUF_HW_WRITE_ONLY          (1UL << 1)
#define CAM_BUF_HW_READ_WRITE          (1UL << 2)
#define CAM_BUF_USER_READ_ONLY         (1UL << 3)
#define CAM_BUF_USER_WRITE_ONLY        (1UL << 4)
#define CAM_BUF_USER_READ_WRITE        (1UL << 5)
#define CAM_BUF_KERNEL_ACCESS          (1UL << 6)

#define CAM_BUF_HAL_UNCACHED           (1UL << 7)
#define CAM_BUF_SAFE_SHAREUSE          (1UL << 8)
#define SEC_BUF_TYPE_PROTECT           (1UL << 9)
#define CAM_BUF_RPC_ALLOC              (1UL << 10)

struct xrisp_control_arg {
	__u32 op_code;
	__u32 size;
	__u64 handle;
};

struct xring_fence_event_head {
	__u32 fence_id;
	__u32 status;
	__u32 event_cause;
	__u64 payload_data[2];
};

struct fence_create_para {
	__u32 fence_id;
	char name[64];
};
struct fence_register_para {
	__u32 fence_id;
	__u64 payload_data[2];
};
struct fence_signal_para {
	__u32 fence_id;
	__u32 status;
	__u32 event_cause;
};

enum {
	XRING_FENCE_CREATE = 1,
	XRING_FENCE_DESTORY,
	XRING_FENCE_REGISTER,
	XRING_FENCE_DEREGISTER,
	XRING_FENCE_SIGNAL,
};

enum xr_camera_power_seq_type {
	SENSOR_DVDD = 0,
	SENSOR_AVDD,
	SENSOR_BOB1,
	SENSOR_AF,
	SENSOR_OIS,
	SENSOR_CAMIO,
	SENSOR_BOB2,
	SENSOR_CLK_VDD,
	SENSOR_RESET,
	SENSOR_MCLK,
	SENSOR_STANDBY,
	SENSOR_VAF_PWDM,
	SENSOR_APERT,
	SENSOR_CUSTOM_GPIO1,
	SENSOR_CUSTOM_GPIO2,
	SERDES_DES_PWDN,
	SERDES_SER_PWDN,
	SENSOR_SEQ_TYPE_MAX,
};

enum cam_power_type {
	POWER_TYPE_SENSOR,
	POWER_TYPE_AF,
	POWER_TYPE_OIS,
	POWER_TYPE_EEPROM,
	POWER_TYPE_APERT,
	POWER_TYPE_MAX,
};

struct xrisp_sensor_power_setting {
	__u8 power_seq_type;
	__u16 delay_milli_seconds;
	__u64 power_seq_value;
};

struct xrisp_sensor_power_ctrl {
	__u8 sensor_id;
	__u8 ois_delay;
	__u8 need_parklens;
	__u8 user;
	__u8 aon_boot_scene;
	__u8 is_probe_event;
	enum cam_power_type power_type;
	__u8 count;
	struct xrisp_sensor_power_setting power_settings[];
};

enum xrisp_cbm_ops {
	XRISP_CBM_BUF_ALLOC_MAP,
	XRISP_CBM_BUF_MAP,
	XRISP_CBM_BUF_RELEASE,
	XRISP_CBM_BUF_CPU_ACCESS_BEGIN,
	XRISP_CBM_BUF_CPU_ACCESS_END,
	XRISP_CBM_BUF_ALLOC_IOVA_REGION,
	XRISP_CBM_BUF_FREE_IOVA_REGION,
	XRISP_CBM_BUF_MAX
};

struct xrisp_cam_buf_desc {
	__u64 buf_handle;
	__s32 fd;
	__u64 hwaddr;
};

enum {
	XRISP_CAM_SHM_REGION_INVALID = 0,
	XRISP_CAM_SHM_REGION_PROVIDER = 1,
	XRISP_CAM_SHM_REGION_CVSDK = 2,
	XRISP_CAM_SHM_REGION_FW_PERVIEW = 3,
	XRISP_CAM_SHM_REGION_FW_SNAPSHOT = 4,
	XRISP_CAM_SHM_REGION_PIPE_GLOBAL = 5,
	XRISP_CAM_SHM_REGION_MEMPOOL = 6,
	XRISP_CAM_SHM_REGION_REALTIME_OFFLINE = 7,
	XRISP_CAM_SHM_REGION_CAPTURE_PIPE = 8,
	XRISP_CAM_SHM_REGION_CDI_INIT = 9,
	XRISP_CAM_SHM_REGION_TUNING_PIPE = 10,
	XRISP_CAM_SHM_REGION_AIAE_PIPE = 11,
	XRISP_CAM_SHM_REGION_MAX = 18,
};

enum xrisp_cam_dvfs_level {
	XRISP_CAM_DVFS_LEVEL_080V = 0,
	XRISP_CAM_DVFS_LEVEL_070V,
	XRISP_CAM_DVFS_LEVEL_060V,
	XRISP_CAM_DVFS_LEVEL_055V,
	XRISP_CAM_DVFS_LEVEL_MAX,
};

enum xrisp_common_ioc_opcode {
	XRISP_COMMON_IOC_GET_TIMESTAMP = 0,
};

struct xrisp_cam_buf_region {
	__u32 region_id;
	__u32 region_handle;
};

struct xrisp_cam_buf_req {
	__u32 buf_region;

	__u32 size;
	__u32 flags;
	struct xrisp_cam_buf_desc desc;
};

struct xrisp_cam_buf_map {
	__s32 fd;
	__u32 buf_region;

	__u32 flags;
	struct xrisp_cam_buf_desc desc;
};

struct xrisp_cam_buf_cache {
	__u64 buf_handle;
	__u32 is_partial;
	__u32 offset;
	__u32 size;
};

struct xrisp_cam_buf_release {
	__u64 buf_handle;
};

enum {
	XRISP_RPROC_POWER_UP,
	XRISP_RPROC_POWER_DOWN,
	XRISP_RPROC_SET_DVFS,
	XRISP_RPROC_SET_MCU_RATE,
};

enum xrisp_power_domain {
	XRISP_FE_CORE_0 = 0,
	XRISP_FE_CORE_1 = 1,
	XRISP_FE_CORE_2 = 2,
	XRISP_BE = 3,
	XRISP_PE = 4,
	MAX_XISP_DOMAIN_NUM,
};

enum xrisp_boot_scene {
	XRISP_NORMAL_BOOT = 0,
	XRISP_SAFE_FACE_BOOT,
	XRISP_SAFE_AON_BOOT,
	XRISP_SHAKE_BOOT,
	XRISP_NSAFE_FACE_BOOT,
	XRISP_BOOT_SCENE_MAX,
};

struct xrisp_power_up {
	__u32 scene;
	__u8 domain[MAX_XISP_DOMAIN_NUM];
};

struct xrisp_power_down {
	__u8 direct_powerdown;
	__u8 domain[MAX_XISP_DOMAIN_NUM];
};

struct xrisp_dvfs {
	__u8 dvfs_set;
};

struct xrisp_mcu_rate {
	__u32 mcu_rate;
};

struct xrisp_msg_buffer_register_o3 {
	__u32 len;
	int fd;
};

struct xrisp_msg_buffer_register {
	__u32 len;
	int fd;
};

struct xrisp_buf_idx_release {
	__u32 idx;
};

enum ioc_ipcm_cmd {
	CAM_IPCM_IOC_CMD_INVALID = 0,
	CAM_IPCM_IOC_CMD_MSG_SEND,
	CAM_IPCM_IOC_CMD_USER_SHM_REGISTER,
	CAM_IPCM_IOC_CMD_USER_SHM_UNREGISTER,
	CAM_IPCM_IOC_CMD_RPC_SEND,
	CAM_IPCM_IOC_CMD_MAX,
};

struct xrisp_msg_send {
	__u64 msg_id;
	__u8 flags;
	__u8 topic;
	__u32 size;
	void *buffer;
};

struct xrisp_timestamp {
	__u64 time_ns;
};

struct xrisp_ocm_buf_info {
	__s32 fd;
	__u64 hwaddr;
	__u32 size;
};

struct xrisp_serdes_power_set {
	__u32 serdes_id;
	__u32 count;
	struct xrisp_sensor_power_setting power_settings[];
};

enum ioc_serdes_cmd {
	CAMERA_IOC_CMD_SERDES_POWER_UP,
	CAMERA_IOC_CMD_SERDES_POWER_DOWN,
	CAMERA_IOC_CMD_SERDES_PWM_ENABLE,
	CAMERA_IOC_CMD_SERDES_PWM_DISABLE,
	CAMERA_IOC_CMD_SERDES_CMD_MAX,
};

enum ioc_camera_cmd {
	CAMERA_IOC_CMD_INVALID = 0,
	CAMERA_IOC_CMD_SENSOR_POWER_UP,
	CAMERA_IOC_CMD_SENSOR_POWER_DOWN,
	CAMERA_IOC_CMD_SENSOR_PARKLENS_START,
	CAMERA_IOC_CMD_DVFS,
	CAMERA_IOC_CMD_ISP_MSG_SEND,
	CAMERA_IOC_CMD_MSG_BUFFER_REGISTER,
	CAMERA_IOC_CMD_MSG_BUFFER_UNREGISTER,
	CAMERA_IOC_CMD_GET_TIMESTAMP,
	CAMERA_IOC_CMD_FLASH,
	CAMERA_IOC_CMD_GET_OCM_BUF,
	CAMERA_IOC_CMD_PUT_OCM_BUF,
	CAMERA_IOC_CMD_OCM_LINK,
	CAMERA_IOC_CMD_OCM_UNLINK,
	CAMERA_IOC_CMD_ISP_RPC_SEND,
	CAMERA_IOC_CMD_MSG_BUFFER_IDX_RELEASE,
	CAMERA_IOC_CMD_CSI_POWER_UP,
	CAMERA_IOC_CMD_CSI_POWER_DOWN,
	CAMERA_IOC_CMD_MAX,
};

enum xrisp_cam_tof {
	XRISP_CAM_TOF_IOCTL_POWER_OFF = 0,
	XRISP_CAM_TOF_IOCTL_POWER_ON,
	XRISP_CAM_TOF_IOCTL_CHIP_INIT,
	XRISP_CAM_TOF_IOCTL_XTALK_CALIB,
	XRISP_CAM_TOF_IOCTL_XTALK_CONFIG,
	XRISP_CAM_TOF_IOCTL_OFFSET_CALIB,
	XRISP_CAM_TOF_IOCTL_OFFSET_CONFIG,
	XRISP_CAM_TOF_IOCTL_SINGLE_RANGE,
	XRISP_CAM_TOF_IOCTL_START_RANGE,
	XRISP_CAM_TOF_IOCTL_STOP_RANGE,
	XRISP_CAM_TOF_IOCTL_RANGE_DATA,
	XRISP_CAM_TOF_IOCTL_PERIOD,
	XRISP_CAM_TOF_IOCTL_READ_REG,
	XRISP_CAM_TOF_IOCTL_WRITE_REG,
	XRISP_CAM_TOF_IOCTL_POWER_MODE,
	XRISP_CAM_TOF_IOCTL_GET_INFO,
	XRISP_CAM_TOF_IOCTL_SET_SPEED_HZ,
	XRISP_CAM_TOF_IOCTL_SET_MODE,
	XRISP_CAM_TOF_IOCTL_TERMINATE,
	XRISP_CAM_TOF_IOCTL_MAX,
};

struct xrisp_cam_tof_range_data {
	__s16 distance;
	__u32 peak;
	__u8 confidence;
	__u32 noise;
	__u32 ambient_rate;
	__u32 integral_times;
	__u64 time_ns;
};

struct xrisp_cam_tof_calib_data {
	__s8 xtalk_cal;
	__u16 xtalk_peak;
	__u8 maxratio;
	__s16 offset_cal;
	__s16 offset_mili;
};

struct xrisp_sensor_power_parklens {
	__u16 cam_id;
	__u16 seq_id;
};

#endif
