
#include "xiaomi_keyboard_ipc_client.h"
#include "xiaomi_keyboard_macro.h"
#include "xiaomi_keyboard.h"
#include "xiaomi_touchpad.h"
#include "xiaomi_keyboard_input.h"
#include "xiaomi_keyboard_chardev.h"
#include "xiaomi_keyboard_notifier.h"
#include "xiaomi_keyboard_cache.h"
#include "xiaomi_keyboard_trace.h"


static void xiaomi_keyboard_specified_packets_detect(char *data)
{
    struct xiaomi_keypad_pdata *keypad_pdata = get_keypad_pdata();
    static bool keyboard_conneted = 0;
    static bool keyboard_pogo_pin = 0;
    static bool keyboard_power = 0;
    static short version_touchpad = 0;
    static short version_176x = 0;
    short pid;
    char command;
    char source;
    char object;
    char hall_n;
    char sleep_status;
    bool prev_connected;

    if (IS_ERR_OR_NULL(keypad_pdata))
    {
        MI_KB_ERR("keypad_pdata err!\n");
        return;
    }

    if (!data)
        return;

    STREAM_TO_UINT8(source, data);
    STREAM_TO_UINT8(object, data);
    STREAM_TO_UINT8(command, data);

    if (command == 0x1 && source == FIELD_176X && object == FIELD_HOST)
    {
        data++; // skip len
        STREAM_TO_UINT16(version_176x, data);
        STREAM_TO_UINT16(version_touchpad, data);
        snprintf(keypad_pdata->vers_keyboard, sizeof(keypad_pdata->vers_keyboard), "%x", version_176x);
        snprintf(keypad_pdata->vers_touchpad, sizeof(keypad_pdata->vers_touchpad), "%x", version_touchpad);
        // 重新接入键盘的时候 TP 动态切换边缘抑制范围
        data++; // skip color
        STREAM_TO_UINT16(pid, data);
        get_touchpad_pdata()->keyboard_pid = pid;
        // MI_KB_LOG("keyboard_pid=%d", pid);
        xiaomi_touchpad_edge_filter_param_set(get_touchpad_pdata()->keyboard_np, pid);

        if (keyboard_conneted & keyboard_power)
        {
            MI_KB_LOG("Connected=[%d] Power=[%d] POGOPIN=[%s] versionKeyboard=[%s] versionTouchpad=[%s]\n",
                     keyboard_conneted, keyboard_power, keyboard_pogo_pin ? "ERROR" : "OK",
                     strlen(keypad_pdata->vers_keyboard) > 0 ? keypad_pdata->vers_keyboard : "null",
                     strlen(keypad_pdata->vers_touchpad) > 0 ? keypad_pdata->vers_touchpad : "null");
        }
        else
        {
            MI_KB_LOG("Connected=[%d] Power=[%d]\n", keyboard_conneted, keyboard_power);
        }
    }
    else if (command == 0xA2 && source == FIELD_176X && object == FIELD_HOST)
    {
        data += 4;
        STREAM_TO_UINT8(keypad_pdata->keyboard_status, data);
        prev_connected = keyboard_conneted;
        keyboard_conneted = (keypad_pdata->keyboard_status >> 0) & 0x01;
        keyboard_power = (keypad_pdata->keyboard_status >> 1) & 0x01;
        keyboard_pogo_pin = (keypad_pdata->keyboard_status >> 6) & 0x01;
        atomic_set(&keypad_pdata->keyboard_hall_s,keyboard_conneted);

        MI_KB_LOG("0xA2 keyboard connect=%d, keyboard_power=%d, keyboard_pogo_pin=%d, prev_connected=%d\n", keyboard_conneted, keyboard_power, keyboard_pogo_pin, prev_connected);
        if (!prev_connected && keyboard_conneted && keyboard_power)
        {
            struct xiaomi_keyboard_notifier_pdata *notifier_pdata = get_keyboard_notifier_pdata();
            if (!IS_ERR_OR_NULL(notifier_pdata)) {
                queue_work(notifier_pdata->event_wq, &notifier_pdata->update_report_rate_work);
                MI_KB_LOG("keyboard connect, resend target_report_interval_ms=%d\n", notifier_pdata->target_report_interval_ms);
            }
        }

        if (keyboard_conneted & keyboard_power)
        {
            MI_KB_LOG("Connected=[%d] Power=[%d] POGOPIN=[%s]\n",
                    keyboard_conneted, keyboard_power, keyboard_pogo_pin ? "ERROR" : "OK");
            xiaomi_keypad_notify(keyboard_pogo_pin ? -1 : 1, version_176x);
        }
        else
        {
            MI_KB_LOG("Connected=[%d] Power=[%d]\n", keyboard_conneted, keyboard_power);
            xiaomi_keypad_notify(0, version_176x);
            if (!keyboard_conneted)
            {
                xiaomi_keyboard_touchpad_packet_recovery();
            }
        }
    }
    // POGOPIN 直连项目中已经废弃此cmd
    else if (command == 0xA4 && source == FIELD_176X && object == FIELD_HOST)
    {
        data = data+3;
        STREAM_TO_UINT8(hall_n, data);
        atomic_set(&keypad_pdata->keyboard_hall_n, hall_n);
        MI_KB_LOG("Connected=[%d] Power=[%d] POGOPIN=[%s] HALL_N=[%s]\n",
                keyboard_conneted, keyboard_power, keyboard_pogo_pin ? "ERROR" : "OK",
                atomic_read(&keypad_pdata->keyboard_hall_n)?"NEAR":"FAR");
    }
#ifdef ENABLE_SUPPORT_FACTORY_AUTO_TEST
    else if (command == 0x30 && source == FIELD_176X && object == FIELD_HOST)
    {
        // factory_auto_test_wakeup(keypad_pdata, &keypad_pdata->vers176x_pkts);
    }
#endif //ENABLE_SUPPORT_FACTORY_AUTO_TEST
    else if (command == 0x28 && source == FIELD_176X && object == FIELD_HOST)
    {
        data++;
        STREAM_TO_UINT8(sleep_status, data);
        atomic_set(&keypad_pdata->keyboard_sleep_status, sleep_status == 0x00 ? 1 : 0);
        MI_KB_LOG("KeyboardSleep=[%d]\n", !sleep_status);
        if (sleep_status)
        {
            struct xiaomi_keyboard_notifier_pdata *notifier_pdata = get_keyboard_notifier_pdata();
            if(!IS_ERR_OR_NULL(notifier_pdata) && notifier_pdata->target_report_interval_ms != notifier_pdata->report_interval_ms) {
                queue_work(notifier_pdata->event_wq, &notifier_pdata->update_report_rate_work);
                MI_KB_LOG("keyboard wakeup, resync report interval %d\n", notifier_pdata->target_report_interval_ms);
            }
        }
    }

}


static int ipc_data_parse(char *data, int datalen)
{
    char *p = data;
    char left;
    unsigned char first_byte;  /*fixed data 0x57*/
    unsigned char second_byte; /*sqe*/
    unsigned char third_byte;  /*fixed data 0x39 , 0x4A , 0x5B , 0x6C*/
    unsigned char fourth_byte; /*fixed data 0x2: mouse  0x5: keyboard 0x19: touch*/
    unsigned short seq = 0;
    int ret = 0;
    struct xiaomi_keyboard_notifier_pdata *notifier_pdata = get_keyboard_notifier_pdata();
    // 0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A0A
    static const unsigned char target_pattern[30] = {
        0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A,
        0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A,
        0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A,
        0x0A, 0x0A, 0x0A, 0x0A, 0x0A, 0x0A
    };
    ATRACE_BEGIN(__func__);

    MI_KB_LOG("datalen=%d\n", datalen);
    rawdata_show("ipc_data_parse", data, datalen);
    if (IS_ERR_OR_NULL(notifier_pdata))
    {
        MI_KB_LOG("get_keyboard_notifier_pdata failed\n");
        ret = -1;
        goto out;
    }

    if (datalen < 0)
    {
        MI_KB_ERR("invalid data length\n");
        ret = -1;
        goto out;
    }

    left = datalen;

    if (memcmp(p, target_pattern, sizeof(target_pattern)) == 0)
    {
        MI_KB_ERR("ADSP crash!\n");
        xiaomi_keyboard_touchpad_packet_recovery();
        ret = 0;
        goto out;
    }
    STREAM_TO_UINT8(first_byte, p);
    left--;
    if (first_byte != 0x57 && first_byte != 0xD7)
    {
        MI_KB_ERR("first_byte error\n");
        rawdata_show("_first_byte_err_", data, datalen);
        ret = -1;
        goto out;
    }

    STREAM_TO_UINT8(second_byte, p);
    left--;

    STREAM_TO_UINT8(third_byte, p);
    left--;

    if (third_byte == 0)
    {
        /*null packet*/
        MI_KB_LOG("third_byte is null, invalid data\n");
        // rawdata_show("_third_byte_null_", data, datalen);
        ret = -1;
        goto out;
    }

    if (third_byte != 0x39 && third_byte != 0x4A && third_byte != 0x5B && third_byte != 0x6C)
    {
        /*no packets include*/
        MI_KB_ERR("third_byte error\n");
        rawdata_show("_third_byte_error_", data, datalen);
        ret = -1;
        goto out;
    }

    while (left > 0)
    {
        STREAM_TO_UINT8(fourth_byte, p);
        STREAM_TO_UINT8(seq, p);
        p -= 2;

        // MI_KB_LOG("FIRST_BYTE=%02x, SECOND_BYTE=%02x, THIRD_BYTE=%02x, FOURTH_BYTE=%x SEQ=%02x\n", first_byte, second_byte, third_byte, fourth_byte,seq);
        switch (fourth_byte)
        {
        case 0x5:
            /*05 00 00 52 00 00 00 00 00 上*/
            /*05 00 00 51 00 00 00 00 00 下*/
            /*05 00 00 70 00 00 00 00 00 锁屏键*/
            if (atomic_read(&notifier_pdata->panel_state))
            {
                keyboard_cache_put();
                xiaomi_keyboard_input_write(EM_PACKET_KEYBOARD, p, 9);
                p += 9;
                left -= 9;
            }
            else
            {
                xiaomi_keyboard_input_wakeup();
                keyboard_cache_insert(EM_PACKET_KEYBOARD, p, 9);
                if (p[3] != 0x70)
                    keyboard_cache_insert(EM_PACKET_KEYBOARD, p, 9);
                p += 9;
                left -= 9;
            }
            break;
        case 0x6:
            if (atomic_read(&notifier_pdata->panel_state))
            {
                keyboard_cache_put();
                xiaomi_keyboard_input_write(EM_PACKET_CONSUMER, p, 5);
                p += 5;
                left -= 5;
            }
            else
            {
                xiaomi_keyboard_input_wakeup();
                keyboard_cache_insert(EM_PACKET_CONSUMER, p, 5);
                p += 5;
                left -= 5;
            }
            break;
        case 0x2:
            xiaomi_keyboard_input_write(EM_PACKET_MOUSE, p, 8);
            p += 8;
            left -= 8;
            break;
        case 0x19:
            if (atomic_read(&notifier_pdata->panel_state) == 0)
            {
                if(!seq)
                {
                    MI_KB_LOG("Touch cannot wakeup pad\n");
                    goto out;
                }
                else
                {
                    xiaomi_keyboard_input_wakeup();
                    xiaomi_keyboard_input_write(EM_PACKET_TOUCH, p, 27);
                }
            }
            else if (xiaomi_touchpad_edge_filter(p) != 0)
            {
                xiaomi_keyboard_input_write(EM_PACKET_TOUCH, p, 27);
            }
            p += 27;
            left -= 27;
            break;
        case 0x22:
            xiaomi_keyboard_specified_packets_detect(p + 2);
            chardev_client_write(p, 16); /* upstreams data via /dev/XiaomiKeyboardDev0 to userspace*/
#ifdef  ENABLE_POGO_CHARGE
            ATRACE_BEGIN("xiaomi_keyboard_vendor_raw_data_inject");
            xiaomi_keyboard_vendor_raw_data_inject(p, 16);
            ATRACE_END();
#endif
            rawdata_show("_vendor_one_16byte_", p, 16);
            p += 16;
            left -= 16;
            break;
        case 0x23:
            xiaomi_keyboard_specified_packets_detect(p + 2);
            chardev_client_write(p, 32);
#ifdef  ENABLE_POGO_CHARGE
            ATRACE_BEGIN("xiaomi_keyboard_vendor_raw_data_inject");
            xiaomi_keyboard_vendor_raw_data_inject(p, 32);
            ATRACE_END();
#endif
            xiaomi_keyboard_input_write(EM_PACKET_VENDOR, p, 32);
            rawdata_show("_vendor_one_32byte_", p, 32);
            p += 32;
            left -= 32;
            break;
        case 0x24:
            xiaomi_keyboard_specified_packets_detect(p + 2);
            chardev_client_write(p, left); /* upstreams data via /dev/XiaomiKeyboardDev0 to userspace*/
#ifdef  ENABLE_POGO_CHARGE
            ATRACE_BEGIN("xiaomi_keyboard_vendor_raw_data_inject");
            // xiaomi_keyboard_vendor_raw_data_inject(p, left);
            ATRACE_END();
#endif
            rawdata_show("_vendor_one_64byte_", p, left);
            ret = -1;
            goto out;
        case 0x26:
            xiaomi_keyboard_specified_packets_detect(p + 2);
            chardev_client_write(p, left); /* upstreams data via /dev/XiaomiKeyboardDev0 to userspace*/
#ifdef  ENABLE_POGO_CHARGE
            ATRACE_BEGIN("xiaomi_keyboard_vendor_raw_data_inject");
            // xiaomi_keyboard_vendor_raw_data_inject(p, left);
            ATRACE_END();
#endif
            rawdata_show("_vendor_two_64byte_", p, left);
            ret = -1;
            goto out;
        default:
            left = 0;
            break;
        }
    }

out:
    ATRACE_END();

    return ret;
}


/************************************ qmi client ********************************/
extern struct shared_buffer xiaomi_keyboard_shared_data;

static int keyboard_ipc_loop(void *data)
{
    while (!kthread_should_stop()) {
        if (down_interruptible(&xiaomi_keyboard_shared_data.data_ready)) {
            break;
        }

        mutex_lock(&xiaomi_keyboard_shared_data.lock);
        // 处理buffer数据（如拷贝、传输等）
        if (xiaomi_keyboard_shared_data.items != NULL) {
            while (xiaomi_keyboard_shared_data.count > 0) {
                ipc_data_parse(xiaomi_keyboard_shared_data.items[xiaomi_keyboard_shared_data.read_index], 128);
                xiaomi_keyboard_shared_data.count--;
                xiaomi_keyboard_shared_data.read_index = (xiaomi_keyboard_shared_data.read_index + 1) % xiaomi_keyboard_shared_data.capacity;
                MI_KB_LOG("%s count = %d, read index = %d.",__func__, xiaomi_keyboard_shared_data.count, xiaomi_keyboard_shared_data.read_index);
            }
        } else {
            MI_KB_LOG("%s xiaomi_keyboard_shared_data.items is NULL",__func__);
        }

        mutex_unlock(&xiaomi_keyboard_shared_data.lock);
    }

    return 0;
}
/************************************ qmi client ********************************/

int xiaomi_keyboard_ipc_client_init(struct xiaomi_keyboard_ipc_client_pdata *pdata)
{
    int ret = 0;
    struct cpumask irq_thread_cpu_mask;
    struct sched_param par = { .sched_priority = MAX_RT_PRIO - 1 };
    int cpu;

    pdata->ipc_thread = kthread_run(keyboard_ipc_loop, NULL, "keyboard_ipc_loop");
    if (IS_ERR_OR_NULL(pdata->ipc_thread)) {
        ret =  PTR_ERR(pdata->ipc_thread);
        goto err_ipc_thread;
    }

    MI_KB_LOG("%s prio improve to %d", __func__, MAX_RT_PRIO - 1);
    sched_setscheduler_nocheck(pdata->ipc_thread, SCHED_FIFO, &par);

    cpumask_clear(&irq_thread_cpu_mask);
    for (cpu = 0; cpu <= 2; cpu++) {
        cpumask_set_cpu(cpu, &irq_thread_cpu_mask);
    }
    set_cpus_allowed_ptr(pdata->ipc_thread, &irq_thread_cpu_mask);
    MI_KB_LOG("%s CPU affinity %d ", __func__, pdata->ipc_thread->nr_cpus_allowed);
    // #ifdef BALANCE_IRQ 这个函数可能要内核模块的适配导出
    // if (set_mi_rq_balance_irq_task(pdata->ipc_thread)) {
    //     MI_KB_LOG("set %s as rq balance vip task ", __func__);
    // }

    MI_KB_LOG("xiaomi_keyboard_ipc_client_init success!");
    return ret;

    kthread_stop(pdata->ipc_thread);
err_ipc_thread:
    return ret;
}

void xiaomi_keyboard_ipc_client_deinit(struct xiaomi_keyboard_ipc_client_pdata *pdata)
{
    kthread_stop(pdata->ipc_thread);
    MI_KB_LOG("xiaomi_keyboard_ipc_client_deinit success!");
}
