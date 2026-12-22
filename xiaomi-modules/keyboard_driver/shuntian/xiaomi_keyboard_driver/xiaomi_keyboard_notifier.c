
#include "xiaomi_keyboard_notifier.h"
#include "xiaomi_keyboard_macro.h"
#include "xiaomi_keyboard_cache.h"
#include "xiaomi_keyboard.h"
#define SCREEN_OFF 0
#define SCREEN_ON 1
#define DATA_LENGTH_WRITE (66)

extern ssize_t xiaomi_keyboard_data_write(const void *user_buf, size_t count);\
static void keyboard_early_resume_work(struct work_struct *work)
{
    struct xiaomi_keyboard_notifier_pdata *pdata =
        container_of(work, struct xiaomi_keyboard_notifier_pdata, early_resume_work);

    MI_KB_LOG("enter\n");

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("pdata err!\n");
        return;
    }

}

static int send_screen_state(int state)
{
    int ret = 0;
    int i = 0;

    char cmd[DATA_LENGTH_WRITE] = {0x32, 0x00, 0x4E, 0x31, 0x80, 0x38, 0x25, 0x01};
    cmd[8] = (char)state;
    for (i = 2; i < 9; i++)
    {
        cmd[9] += cmd[i]; /*cal sum*/
    }
    MI_KB_LOG("send screen state:%d\n", state);
    rawdata_show("write cmd", cmd, sizeof(cmd));
    ret = xiaomi_keyboard_data_write(cmd, sizeof(cmd));
    return ret;
}

static int send_report_interval(int interval_ms)
{
    int ret = 0;
    int i = 0;

    char cmd[DATA_LENGTH_WRITE] = {0x32, 0x00, 0x4E, 0x31, 0x80, 0x38, 0x1F, 0x01};
    cmd[8] = (char)interval_ms;
    for (i = 2; i < 9; i++)
    {
        cmd[9] += cmd[i]; /*cal sum*/
    }
    MI_KB_LOG("set touchpad report interval:%d ms\n", interval_ms);
    rawdata_show("write report rate cmd", cmd, sizeof(cmd));
    ret = xiaomi_keyboard_data_write(cmd, sizeof(cmd));
    return ret;
}

static void keyboard_resume_work(struct work_struct *work)
{
    int ret = 0;
    struct xiaomi_keyboard_notifier_pdata *pdata =
        container_of(work, struct xiaomi_keyboard_notifier_pdata, resume_work);

    MI_KB_LOG("enter\n");

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("pdata err!\n");
        return;
    }
    ret = keyboard_cache_put();
    if (ret < 0)
        MI_KB_ERR("keyboard_cache_put err:%d\n", ret);

    atomic_set(&pdata->panel_state, 1);

    ret = send_screen_state(SCREEN_ON);
    MI_KB_LOG("send screen on:%d\n", ret);
}

static void keyboard_early_suspend_work(struct work_struct *work)
{
    int ret = 0;
    struct xiaomi_keyboard_notifier_pdata *pdata =
        container_of(work, struct xiaomi_keyboard_notifier_pdata, early_suspend_work);

    MI_KB_LOG("enter\n");

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("pdata err!\n");
        return;
    }
    ret = send_screen_state(SCREEN_OFF);
    MI_KB_LOG("send screen off:%d\n", ret);
}

static void keyboard_suspend_work(struct work_struct *work)
{
    struct xiaomi_keyboard_notifier_pdata *pdata =
        container_of(work, struct xiaomi_keyboard_notifier_pdata, suspend_work);

    MI_KB_LOG("enter\n");

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("pdata err!\n");
        return;
    }

    atomic_set(&pdata->panel_state, 0);
}

static void touchpad_update_report_rate_work(struct work_struct *work)
{
    int ret = 0;
    struct xiaomi_keyboard_notifier_pdata *pdata =
        container_of(work, struct xiaomi_keyboard_notifier_pdata, update_report_rate_work);

    if (IS_ERR_OR_NULL(pdata))
    {
        MI_KB_ERR("pdata err!\n");
        return;
    }

    ret = send_report_interval(pdata->target_report_interval_ms);
    if (ret < 0) {
        MI_KB_ERR("send report interval err:%d\n", ret);
    } else {
        pdata->report_interval_ms = pdata->target_report_interval_ms;
    }
}

static bool is_idle_fps(int fps)
{
    return (fps <= 50);
}

static int map_report_interval_ms(int fps)
{
    int report_interval_ms = 0;
    switch (fps) {
    case 90:
        report_interval_ms = 11;
        break;
    case 60:
    case 120:
        report_interval_ms = 8;
        break;
    case 144:
        report_interval_ms = 7;
        break;
    default:
        report_interval_ms = -1;
        break;
    }
    return report_interval_ms;
}


static int keyboard_check_panel(struct xiaomi_keyboard_notifier_pdata *pdata, struct device_node *np)
{
    int i;
    int count;
    struct device_node *node;
    struct drm_panel *panel;

    count = of_count_phandle_with_args(np, "panel", NULL);
    MI_KB_LOG("panel count=%d\n", count);
    if (count <= 0)
        return -ENODEV;

    for (i = 0; i < count; i++)
    {
        node = of_parse_phandle(np, "panel", i);
        panel = of_drm_find_panel(node);
        of_node_put(node);
        if (!IS_ERR(panel))
        {
            pdata->active_panel = panel;
            if (pdata->active_panel)
            {
                MI_KB_LOG("check panel ok\n");
            }
            return 0;
        }
        else
        {
            pdata->active_panel = NULL;
        }
    }
    return PTR_ERR(panel);
}

static void keyboard_drm_notifier_callback(enum panel_event_notifier_tag notifier_tag,
                                           struct panel_event_notification *notification, void *client_data)
{
    struct xiaomi_keyboard_notifier_pdata *pdata = (struct xiaomi_keyboard_notifier_pdata *)client_data;

    if (!notification)
    {
        MI_KB_ERR("Invalid notification\n");
        return;
    }

    switch (notification->notif_type)
    {
    case DRM_PANEL_EVENT_UNBLANK:
        if (notification->notif_data.early_trigger)
        {
            queue_work(pdata->event_wq, &pdata->early_resume_work);
            MI_KB_LOG("early_trigger keyboard resume\n");
        }
        else
        {
            queue_work(pdata->event_wq, &pdata->resume_work);
            MI_KB_LOG("keyboard resume\n");
        }
        break;
    case DRM_PANEL_EVENT_BLANK:
    case DRM_PANEL_EVENT_BLANK_LP:
        if (notification->notif_data.early_trigger)
        {
            queue_work(pdata->event_wq, &pdata->early_suspend_work);
            MI_KB_LOG("early_trigger keyboard suspend\n");
        }
        else
        {
            queue_work(pdata->event_wq, &pdata->suspend_work);
            MI_KB_LOG("keyboard suspend\n");
        }
        break;
    case DRM_PANEL_EVENT_FPS_CHANGE:
        if (notification->notif_data.early_trigger == 0) {
            //亮屏
            if (!atomic_read(&pdata->panel_state)) {
                MI_KB_LOG("ignore fps change when panel off\n");
                break;
            }

            //非idle fps
            if (is_idle_fps(notification->notif_data.new_fps)) {
                MI_KB_LOG("ignore idle fps: %d\n", notification->notif_data.new_fps);
                break;
            }

            //映射报点间隔
            int interval = map_report_interval_ms(notification->notif_data.new_fps);
            if (interval < 0) {
                MI_KB_LOG("unmapped fps: %d\n", notification->notif_data.new_fps);
                break;
            } else {
                pdata->target_report_interval_ms = interval;
                MI_KB_LOG("Received fps change old fps: %d new fps:%d, target report interval: %d\n",
                    notification->notif_data.old_fps, notification->notif_data.new_fps, pdata->target_report_interval_ms);
            }

            //键盘连接
            struct xiaomi_keypad_pdata *keypad = get_keypad_pdata();
            if (!keypad || !atomic_read(&keypad->keyboard_hall_s)) {
                MI_KB_LOG("ignore fps change, keyboard not connected\n");
                break;
            }

            if (atomic_read(&keypad->keyboard_sleep_status)) {
                MI_KB_LOG("keyboard is sleeping, skip report rate cmd\n");
                break;
            }

            //set report rate to IC
            if (pdata->target_report_interval_ms != pdata->report_interval_ms) {
                queue_work(pdata->event_wq, &pdata->update_report_rate_work);
            }
        }
        break;
    default:
        // MI_KB_DEBUG("notif_type=%d\n", notification->notif_type);
        break;
    }
}

int xiaomi_keyboard_notifier_init(struct xiaomi_keyboard_notifier_pdata *pdata, struct device_node *np)
{
    int ret = 0;
    MI_KB_LOG("enter\n");
    ret = keyboard_check_panel(pdata, np);
    if (ret == -EPROBE_DEFER)
    {
        MI_KB_LOG("panel not ready, wait retry!!!\n");
        goto err_check_panel;
    }
    if (ret)
    {
        MI_KB_ERR("ret=%d\n", ret);
        ret = -ENODEV;
        goto err_check_panel;
    }

    pdata->event_wq = create_singlethread_workqueue("kb-event-queue");
    if (!pdata->event_wq)
    {
        MI_KB_ERR("Can not create work thread for suspend/resume!!");
        ret = -ENOMEM;
        goto err_create_workqueue;
    }

    INIT_WORK(&pdata->early_resume_work, keyboard_early_resume_work);
    INIT_WORK(&pdata->resume_work, keyboard_resume_work);
    INIT_WORK(&pdata->early_suspend_work, keyboard_early_suspend_work);
    INIT_WORK(&pdata->suspend_work, keyboard_suspend_work);
    INIT_WORK(&pdata->update_report_rate_work, touchpad_update_report_rate_work);
    pdata->target_report_interval_ms = 8;
    pdata->report_interval_ms = 8;

    if (pdata->active_panel)
    {
        pdata->notifier_cookie = panel_event_notifier_register(PANEL_EVENT_NOTIFICATION_PRIMARY,
                                                               PANEL_EVENT_NOTIFIER_CLIENT_KEYBOARD, pdata->active_panel,
                                                               keyboard_drm_notifier_callback, (void *)pdata);
        if (!pdata->notifier_cookie)
        {
            MI_KB_LOG("register drm_notifier failed. \n");
            goto err_register_drm_notif_failed;
        }
    }

    atomic_set(&pdata->panel_state, 1);

    MI_KB_LOG("success. \n");
    return ret;

err_register_drm_notif_failed:
    if (pdata->event_wq)
    {
        destroy_workqueue(pdata->event_wq);
    }
err_create_workqueue:
err_check_panel:
    return ret;
}


void xiaomi_keyboard_notifier_deinit(struct xiaomi_keyboard_notifier_pdata *pdata)
{
    MI_KB_LOG("enter\n");
    if (pdata->active_panel && pdata->notifier_cookie)
    {
        panel_event_notifier_unregister(pdata->notifier_cookie);
    }
    destroy_workqueue(pdata->event_wq);
}