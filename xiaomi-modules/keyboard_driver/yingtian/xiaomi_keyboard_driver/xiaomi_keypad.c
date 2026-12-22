#include "xiaomi_keyboard_macro.h"
#include "xiaomi_keypad.h"
#include "xiaomi_keypad_sysfs.h"
#include "xiaomi_keyboard.h"

void xiaomi_keypad_notify(int keyboard_state, short keyboard_firmware_version)
{
    struct xiaomi_keypad_pdata *pdata = get_keypad_pdata();
    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("get_keypad_pdata fail!\n");
        return;
    }
    pdata->info_node.keyboard_state = keyboard_state;
    pdata->info_node.keyboard_firmware_version = keyboard_firmware_version;
    sysfs_notify(&pdata->dev->kobj, NULL, "keyboard_status_param");
}
EXPORT_SYMBOL_GPL(xiaomi_keypad_notify);

void xiaomi_keypad_event_buf_init(struct last_keypad_event *pdata)
{
    int i;
    struct keypad_event *ke = NULL;

    ke = pdata->keypad_event_buf;
    for (i = 0; i < LAST_KEYPAD_EVENTS_MAX; ++i)
    {
        ke[i].input_dev_name = NULL;
    }
}

int xiaomi_keypad_init(struct class *class, dev_t dev_num, struct xiaomi_keypad_pdata *pdata)
{
    int ret = 0;

    pdata->class = class;
    pdata->dev_num = dev_num;
    pdata->info_node.keyboard_state = 0;
    pdata->info_node.keyboard_firmware_version = 0;
    pdata->dev = device_create(pdata->class, NULL, dev_num, pdata, "keypad");
    if (IS_ERR_OR_NULL(pdata->dev))
    {
        ret = -ENODEV;
        goto err_keypad_create;
    }

    ret = xiaomi_keypad_sysfs_init(pdata);
    if (ret)
    {
        MI_KB_ERR("xiaomi_keypad_sysfs_init fail! ret = %d", ret);
        goto err_xiaomi_keypad_sysfs_init;
    }
    xiaomi_keypad_event_buf_init(&pdata->last_keypad_events);
    MI_KB_LOG("xiaomi_keypad_init success!");

    return 0;

    xiaomi_keypad_sysfs_deinit(pdata);
err_xiaomi_keypad_sysfs_init:
    device_destroy(pdata->class, pdata->dev_num);
err_keypad_create:
    return ret;
}

void xiaomi_keypad_deinit(struct xiaomi_keypad_pdata *pdata)
{
    xiaomi_keypad_sysfs_deinit(pdata);
    device_destroy(pdata->class, pdata->dev_num);
    MI_KB_LOG("xiaomi_keypad_deinit success!");
}

