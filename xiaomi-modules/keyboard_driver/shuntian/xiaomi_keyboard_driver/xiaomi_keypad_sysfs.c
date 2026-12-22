#include "xiaomi_keyboard_macro.h"
#include "xiaomi_keypad_sysfs.h"
#include "xiaomi_keyboard_chardev.h"
#include "xiaomi_keyboard.h"

extern ssize_t xiaomi_keyboard_data_write(const void *user_buf, size_t count);

int debug_level = INFO_LEVEL;

static ssize_t debug_level_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    return sprintf(buf, "debug_level=%d\n", debug_level);
}

static ssize_t debug_level_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
    int ret;
    unsigned int i;
    unsigned char debug_level_data[16] = {0x27, 0x00, 0xff, 0xff, 0xff};

    ret = kstrtouint(buf, 10, &i);
    if (ret)
        return 0;

    debug_level = i;
    debug_level_data[1] = (unsigned char)i;
    chardev_client_write(debug_level_data, 16);

    return count;
}

static ssize_t version_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    struct xiaomi_keypad_pdata *keypad_pdata = get_keypad_pdata();
    bool keyboard_conneted = 0;
    bool keyboard_power = 0;
    bool keyboard_pogo_pin = 0;
    int ret;

    if (IS_ERR_OR_NULL(keypad_pdata))
    {
        MI_KB_ERR("keypad_pdata is NULL\n");
        return -EINVAL;
    }

    keyboard_conneted = (keypad_pdata->keyboard_status >> 0) & 0x01;
    keyboard_power = (keypad_pdata->keyboard_status >> 1) & 0x01;
    keyboard_pogo_pin = (keypad_pdata->keyboard_status >> 6) & 0x01;

    if (keyboard_conneted & keyboard_power)
    {
        ret = sysfs_emit(buf, "Connected=[%d] Power=[%d] POGOPIN=[%s] versionKeyboard=[%s] versionTouchpad=[%s] HALL_HOLSTER=[%s]\n",
                keyboard_conneted, keyboard_power, keyboard_pogo_pin ? "ERROR" : "OK",
                strlen(keypad_pdata->vers_keyboard) > 0 ? keypad_pdata->vers_keyboard : "null",
                strlen(keypad_pdata->vers_touchpad) > 0 ? keypad_pdata->vers_touchpad : "null",
                atomic_read(&keypad_pdata->keyboard_hall_n) ? "NEAR" : "FAR");
    }
    else
    {
        ret = sysfs_emit(buf, "Connected=[%d] Power=[%d] HALL_HOLSTER=[%s]\n",
                keyboard_conneted, keyboard_power,
                atomic_read(&keypad_pdata->keyboard_hall_n) ? "NEAR" : "FAR");
    }

    return ret;
}

static ssize_t version_store(struct device *dev, struct device_attribute *attr, const char *buf, size_t count)
{
    struct xiaomi_keypad_pdata *keypad_pdata = get_keypad_pdata();

    if (keypad_pdata)
    {
        int i = 0;

        char read_keyboard_status[DATA_LENGTH_WRITE] = {0x32, 0x00, 0x4E, 0x31, FIELD_HOST, FIELD_176X, 0xA1, 0x01, 0x01, 0x00};
        char read_keyboard_vers_cmd[DATA_LENGTH_WRITE] = {0x32, 0x00, 0x4F, 0x30, FIELD_HOST, FIELD_176X, 0x01, 0x00};

        for (i = 2; i < 9; i++)
            read_keyboard_status[9] += read_keyboard_status[i]; /*cal sum*/

        rawdata_show("request keyboard hall status", read_keyboard_status, sizeof(read_keyboard_status));
        xiaomi_keyboard_data_write(read_keyboard_status, sizeof(read_keyboard_status));

        msleep(10);

        memset(keypad_pdata->vers_keyboard, 0, sizeof(keypad_pdata->vers_keyboard));
        memset(keypad_pdata->vers_touchpad, 0, sizeof(keypad_pdata->vers_touchpad));
        for (i = 2; i < 8; i++)
            read_keyboard_vers_cmd[8] += read_keyboard_vers_cmd[i]; /*cal sum*/

        rawdata_show("request keyboard version", read_keyboard_vers_cmd, sizeof(read_keyboard_vers_cmd));
        xiaomi_keyboard_data_write(read_keyboard_vers_cmd, sizeof(read_keyboard_vers_cmd));
    }

    return count;
}

static ssize_t keyboard_status_param_show(struct device *dev, struct device_attribute *attr, char *buf)
{
    struct xiaomi_keypad_pdata *pdata = dev_get_drvdata(dev);
    int ret = 0;

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("get_keypad_pdata fail!\n");
        return -1;
    }
    memcpy(buf, &pdata->info_node, sizeof(pdata->info_node));
    ret = sizeof(pdata->info_node);
    return ret;
}

static DEVICE_ATTR(debug_level, 0600, debug_level_show, debug_level_store);
static DEVICE_ATTR(version, 0600, version_show, version_store);
static DEVICE_ATTR(keyboard_status_param, S_IRUGO,
                   keyboard_status_param_show, NULL);

static struct attribute *keypad_attr_group[] = {
    &dev_attr_debug_level.attr,
    &dev_attr_version.attr,
    &dev_attr_keyboard_status_param.attr,
    NULL,
};

int xiaomi_keypad_sysfs_init(struct xiaomi_keypad_pdata *pdata)
{
    int ret;

    pdata->attrs.attrs = keypad_attr_group;
    ret = sysfs_create_group(&pdata->dev->kobj, &pdata->attrs);
    if (ret)
    {
        MI_KB_ERR("Cannot create sysfs structure! ret = %d\n", ret);
        ret = -ENODEV;
    }

    MI_KB_LOG("xiaomi_keypad_sysfs_init success!");

    return ret;
}

void xiaomi_keypad_sysfs_deinit(struct xiaomi_keypad_pdata *pdata)
{
    sysfs_remove_group(&pdata->dev->kobj, &pdata->attrs);

    MI_KB_LOG("xiaomi_keypad_sysfs_deinit success!");
}


