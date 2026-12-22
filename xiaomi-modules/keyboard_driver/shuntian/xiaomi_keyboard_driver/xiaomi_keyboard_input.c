#include "xiaomi_keyboard_input.h"
#include "xiaomi_keyboard_input_descriptor.h"
#include "xiaomi_keyboard_macro.h"
#include "xiaomi_keyboard.h"
#include "xiaomi_keyboard_notifier.h"
#include "xiaomi_keyboard_trace.h"

/*定义虚拟化的键盘,鼠标,触摸设备*/
static struct input_create_dev keypad_device =
{
        .name = "Xiaomi Keyboard",
        .rd_data = hid_keypad_descriptor,
        .rd_size = sizeof(hid_keypad_descriptor),
        .vendor = 0x15D9,
        .product = 0xA3,
        .bus = BUS_VIRTUAL,
};

static struct input_create_dev consumer_device =
{
        .name = "Xiaomi Consumer",
        .rd_data = hid_consumer_descriptor,
        .rd_size = sizeof(hid_consumer_descriptor),
        .vendor = 0x15D9,
        .product = 0xA4,
        .bus = BUS_VIRTUAL,
};
/*鼠标通道*/
static struct input_create_dev mouse_device =
{
        .name = "Xiaomi Mouse",
        .rd_data = hid_mouse_descriptor,
        .rd_size = sizeof(hid_mouse_descriptor),
        .vendor = 0x15D9,
        .product = 0xA2,
        .bus = BUS_VIRTUAL,
};
/*触摸通道*/
static struct input_create_dev touchpad_device =
{
        .name = "Xiaomi Touch",
        .rd_data = hid_touchpad_descriptor,
        .rd_size = sizeof(hid_touchpad_descriptor),
        .vendor = 0x15D9,
        .product = 0xA1,
        .bus = BUS_VIRTUAL,
};

void xiaomi_keyboard_touchpad_packet_recovery(void)
{
    // struct xiaomi_keyboard_input_pdata *pdata = get_keyboard_input_pdata();
    char *pdata_buf = get_touchpad_pdata()->last_touchpad_buf;
    int len = get_touchpad_pdata()->last_touchpad_len;
    char release_key[9] = {0x05,0x00,0x00,0x00,0x00,0x00,0x00,0x00,0x00};

    pdata_buf[2] = 0x04;
    pdata_buf[10] = 0x04;
    pdata_buf[18] = 0x04;

    rawdata_show("xiaomi_keyboard_touchpad_packet_recovery", pdata_buf, len);
    if (xiaomi_touchpad_edge_filter(pdata_buf) != 0)
        xiaomi_keyboard_input_write(EM_PACKET_TOUCH, pdata_buf, 27);
    xiaomi_keyboard_input_write(EM_PACKET_KEYBOARD, release_key, 9);
}

int xiaomi_keyboard_input_write(EM_PacketType type, void *buf, size_t len)
{
    int ret = -1;
    struct xiaomi_keyboard_input_pdata *pdata = get_keyboard_input_pdata();
    unsigned char *first_byte_ptr;

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("Invaild pdata\n");
        return -EINVAL;
    }

    ATRACE_BEGIN(__func__);

    rawdata_show("xiaomi_keyboard_input_write", buf, len);
    switch (type)
    {
    case EM_PACKET_KEYBOARD:
        xiaomi_touchpoad_dynamic_set(buf,len);
        ret = hid_input_report(pdata->virtual_keypad_dev, HID_INPUT_REPORT, buf, min_t(size_t, len, 100), 0);
        if (ret)
            MI_KB_ERR("xiaomi_keyboard_input_write: report keyboard event err: %d \n", ret);
        break;

    case EM_PACKET_CONSUMER:
        ret = hid_input_report(pdata->virtual_consumer_dev, HID_INPUT_REPORT, buf, min_t(size_t, len, 100), 0);
        if (ret)
            MI_KB_ERR("xiaomi_keyboard_input_write: report keyboard event err: %d \n", ret);
        break;

    case EM_PACKET_MOUSE:
        hid_input_report(pdata->virtual_mouse_dev, HID_INPUT_REPORT, buf, min_t(size_t, len, 100), 0);
        break;

    case EM_PACKET_TOUCH:
        first_byte_ptr = buf;
        // record the last package
        if (first_byte_ptr[0] == 0x19)
        {
            memcpy(get_touchpad_pdata()->last_touchpad_buf, buf, len);
            get_touchpad_pdata()->last_touchpad_len = len;
            rawdata_show("first_byte_ptr[0] == 0x19", buf, len);
        }
        hid_input_report(pdata->virtual_touchpad_dev, HID_INPUT_REPORT, buf, min_t(size_t, len, 100), 0);
        break;

    default:
        break;
    }
    ATRACE_END();

    return 0;
}

static int xiaomi_keyboard_input_hid_start(struct hid_device *hid)
{
    return 0;
}

static void xiaomi_keyboard_input_hid_stop(struct hid_device *hid)
{
    hid->claimed = 0;
}

static int xiaomi_keyboard_input_hid_open(struct hid_device *hid)
{
    return 0;
}

static void xiaomi_keyboard_input_hid_close(struct hid_device *hid)
{
}

static int xiaomi_keyboard_input_hid_parse(struct hid_device *hid)
{
    struct input_create_dev *ev = hid->driver_data;
    return hid_parse_report(hid, ev->rd_data, ev->rd_size);
}

static int xiaomi_keyboard_input_raw_request(struct hid_device *hdev, unsigned char reportnum,
                                     __u8 *buf, size_t len, unsigned char rtype, int reqtype)
{
    return len;
}

static int xiaomi_keyboard_input_set_report(struct hid_device *hid, __u8 *buf, size_t size)
{

    if (IS_ERR(hid))
    {
        MI_KB_ERR("Invaild argment\n");
        return -EINVAL;
    }

    if (size == 0)
    {
        MI_KB_ERR("Invaild argment\n");
        return -EINVAL;
    }

    if (IS_ERR(buf))
    {
        MI_KB_ERR("Invaild argment\n");
        return -EINVAL;
    }

    rawdata_show("would not write i2c cmd", buf, size);
    return -EINVAL;

}

static struct hid_ll_driver xiaomi_keyboard_hid_ll_driver = {
    .start = xiaomi_keyboard_input_hid_start, /*call on probe dev*/
    .stop = xiaomi_keyboard_input_hid_stop,   /*call on remove dev*/
    .open = xiaomi_keyboard_input_hid_open,   /*call on input layer open*/
    .close = xiaomi_keyboard_input_hid_close, /*call on i input layer close*/
    .parse = xiaomi_keyboard_input_hid_parse, /*copy report map description*/
    .raw_request = xiaomi_keyboard_input_raw_request,
    .output_report = xiaomi_keyboard_input_set_report,
};

static struct hid_device *xiaomi_keyboard_input_create(struct input_create_dev *ev)
{
    struct hid_device *hid = NULL;
    int ret;

    hid = hid_allocate_device();
    if (IS_ERR_OR_NULL(hid))
    {
        ret = PTR_ERR(hid);
        return NULL;
    }

    strncpy(hid->name, ev->name, 127);
    hid->name[127] = 0;
    strncpy(hid->phys, ev->phys, 63);
    hid->phys[63] = 0;
    strncpy(hid->uniq, ev->uniq, 63);
    hid->uniq[63] = 0;

    hid->ll_driver = &xiaomi_keyboard_hid_ll_driver;
    hid->bus = ev->bus;
    hid->vendor = ev->vendor;
    hid->product = ev->product;
    hid->version = ev->version;
    hid->country = ev->country;
    hid->driver_data = ev;
    hid->dev.parent = NULL;

    ret = hid_add_device(hid);
    if (ret)
    {
        hid_err(hid, "Cannot register HID device\n");
        goto err_hid;
    }

    return hid;

err_hid:

    hid_destroy_device(hid);
    return NULL;
}

void xiaomi_keyboard_input_wakeup(void)
{
    struct xiaomi_keyboard_notifier_pdata *notifier_pdata = get_keyboard_notifier_pdata();
    struct xiaomi_keyboard_input_pdata *input_pdata = get_keyboard_input_pdata();

    if (IS_ERR_OR_NULL(notifier_pdata))
    {
        MI_KB_ERR("Invaild notifier_pdata\n");
        return;
    }

    if (IS_ERR_OR_NULL(input_pdata))
    {
        MI_KB_ERR("Invaild input_pdata\n");
        return;
    }

    if (!atomic_read(&notifier_pdata->panel_state)){
        MI_KB_LOG("report wakeup keyevent\n");
        input_report_key(input_pdata->input_dev, KEY_WAKEUP, 1);
        input_sync(input_pdata->input_dev);
        input_report_key(input_pdata->input_dev, KEY_WAKEUP, 0);
        input_sync(input_pdata->input_dev);
    }
}

int xiaomi_keyboard_input_init(struct xiaomi_keyboard_input_pdata *pdata)
{
    int ret = 0;

    pdata->keypad_device = &keypad_device;
    pdata->mouse_device = &mouse_device;
    pdata->touchpad_device = &touchpad_device;
    pdata->consumer_device = &consumer_device;

    pdata->virtual_keypad_dev = xiaomi_keyboard_input_create(pdata->keypad_device);
    if (IS_ERR_OR_NULL(pdata->virtual_keypad_dev))
    {
        ret = -EINVAL;
        goto err1;
    }   

    pdata->virtual_mouse_dev = xiaomi_keyboard_input_create(pdata->mouse_device);
    if (IS_ERR_OR_NULL(pdata->virtual_mouse_dev))
    {
        ret = -EINVAL;
        goto err2;
    }

    pdata->virtual_touchpad_dev = xiaomi_keyboard_input_create(pdata->touchpad_device);
    if (IS_ERR_OR_NULL(pdata->virtual_touchpad_dev))
    {
        ret = -EINVAL;
        goto err3;
    }

    pdata->virtual_consumer_dev = xiaomi_keyboard_input_create(pdata->consumer_device);
    if (IS_ERR_OR_NULL(pdata->virtual_consumer_dev))
    {
        ret = -EINVAL;
        goto err4;
    }

    pdata->input_dev = input_allocate_device();
    if (!pdata->input_dev)
    {
        MI_KB_ERR("No such input device defined! \n");
        ret =  -ENOMEM;
        goto err_input_allocate_device;
    }

    __set_bit(EV_SYN, pdata->input_dev->evbit);
    __set_bit(EV_KEY, pdata->input_dev->evbit);
    pdata->input_dev->name = "xiaomi keyboard WakeUp";
    pdata->input_dev->id.product = 0x94;
    pdata->input_dev->id.vendor = 0x0827;

    input_set_capability(pdata->input_dev, EV_KEY, KEY_WAKEUP);

    ret = input_register_device(pdata->input_dev);
    if (ret)
    {
        MI_KB_ERR("No such input device\n");
        goto err_input_register_device;
    }

    MI_KB_LOG("input create ok\n");

    return ret;

    input_unregister_device(pdata->input_dev);
err_input_register_device:
    input_free_device(pdata->input_dev);
err_input_allocate_device:
    hid_destroy_device(pdata->virtual_consumer_dev);
err4:
    hid_destroy_device(pdata->virtual_touchpad_dev);
err3:
    hid_destroy_device(pdata->virtual_mouse_dev);
err2:
    hid_destroy_device(pdata->virtual_keypad_dev);
err1:
    MI_KB_ERR("input create err\n");
    return ret;
}

void xiaomi_keyboard_input_deinit(struct xiaomi_keyboard_input_pdata *pdata)
{
    if (!IS_ERR_OR_NULL(pdata->virtual_keypad_dev))
        hid_destroy_device(pdata->virtual_keypad_dev);

    if (!IS_ERR_OR_NULL(pdata->virtual_mouse_dev))
        hid_destroy_device(pdata->virtual_mouse_dev);

    if (!IS_ERR_OR_NULL(pdata->virtual_touchpad_dev))
        hid_destroy_device(pdata->virtual_touchpad_dev);

    if (!IS_ERR_OR_NULL(pdata->virtual_consumer_dev))
        hid_destroy_device(pdata->virtual_consumer_dev);

    if (!IS_ERR_OR_NULL(pdata->input_dev))
    {
        input_unregister_device(pdata->input_dev);
        input_free_device(pdata->input_dev);
    }

    MI_KB_LOG("input release ok\n");
}

