#include "xiaomi_keyboard_cache.h"
#include "xiaomi_keyboard.h"
#include "xiaomi_keyboard_trace.h"

void keyboard_cache_expire(struct work_struct *work)
{
    struct xiaomi_keyboard_cache_pdata *input_cache = container_of(work, struct xiaomi_keyboard_cache_pdata, cache_work);
    cache_buffer *cache_node;
    __u8 read_pos;

    ATRACE_BEGIN(__func__);

    MI_KB_LOG("cache time expire\n");

    if (IS_ERR_OR_NULL(input_cache))
    {
        MI_KB_ERR("invalid cache struct\n");
        goto out;
    }

    mutex_lock(&input_cache->cache_mutex);

    while (input_cache->cache_cnt)
    {
        read_pos = input_cache->cache_read_pos % MAX_CACHE_BLOCKS;
        cache_node = &input_cache->cache_buf[read_pos];
        rawdata_show("cache put", cache_node->data, cache_node->datalen);
        xiaomi_keyboard_input_write(cache_node->type, cache_node->data, cache_node->datalen);
        input_cache->cache_read_pos++;
        input_cache->cache_cnt--;
        ATRACE_INT("keyboard_input_cache", input_cache->cache_cnt);
    }

    mutex_unlock(&input_cache->cache_mutex);

    ATRACE_INT("keyboard_input_cache", input_cache->cache_cnt);
out:
    ATRACE_END();
    return;
}

void keyboard_cache_timer_callback(struct timer_list *t)
{
    struct xiaomi_keyboard_cache_pdata *input_cache = container_of(t, struct xiaomi_keyboard_cache_pdata, cache_timer);

    queue_work(input_cache->cache_wq, &input_cache->cache_work);
}

int keyboard_cache_put(void)
{
    struct xiaomi_keyboard_cache_pdata *input_cache = get_keyboard_cache_pdata();
    cache_buffer *cache_node;
    int ret = 0;
    __u8 read_pos;

    ATRACE_BEGIN(__func__);

    if (IS_ERR_OR_NULL(input_cache))
    {
        MI_KB_ERR("invalid cache struct\n");
        ret = -1;
        goto out;
    }

    if (timer_pending(&input_cache->cache_timer))
        del_timer_sync(&input_cache->cache_timer);

    mutex_lock(&input_cache->cache_mutex);

    while (input_cache->cache_cnt)
    {
        read_pos = input_cache->cache_read_pos % MAX_CACHE_BLOCKS;
        cache_node = &input_cache->cache_buf[read_pos];
        rawdata_show("cache put", cache_node->data, cache_node->datalen);
        if (!(cache_node->type == EM_PACKET_KEYBOARD &&
                cache_node->datalen >= 4 && cache_node->data[3] == 0x70))
            xiaomi_keyboard_input_write(cache_node->type, cache_node->data, cache_node->datalen);
        input_cache->cache_read_pos++;
        input_cache->cache_cnt--;
    }

    mutex_unlock(&input_cache->cache_mutex);

    ATRACE_INT("keyboard_input_cache", input_cache->cache_cnt);
out:
    ATRACE_END();

    return ret;
}

int keyboard_cache_insert(EM_PacketType type, void *data, size_t datalen)
{
    struct xiaomi_keyboard_cache_pdata *input_cache = get_keyboard_cache_pdata();
    __u8 write_pos;
    int ret = 0;

    ATRACE_BEGIN(__func__);

    if (IS_ERR_OR_NULL(input_cache))
    {
        MI_KB_ERR("invalid cache struct\n");
        ret = -1;
        goto out;
    }

    if (!data)
    {
        ret = -1;
        goto out;
    }

    rawdata_show("cache insert", data, datalen);

    mutex_lock(&input_cache->cache_mutex);

    if (input_cache->cache_cnt < MAX_CACHE_BLOCKS)
    {
        write_pos = input_cache->cache_write_pos % MAX_CACHE_BLOCKS;
        MI_KB_LOG("cache write_pos %d\n", write_pos);
        memcpy(input_cache->cache_buf[write_pos].data, data, datalen);
        input_cache->cache_buf[write_pos].datalen = datalen;
        input_cache->cache_buf[write_pos].type = type;
        input_cache->cache_write_pos++;
        input_cache->cache_cnt++;
        mod_timer(&input_cache->cache_timer, jiffies + 2 * HZ);
        MI_KB_LOG("cache time update\n");
    }
    else
    {
        ret = -1;
        MI_KB_LOG("cache is full\n");
    }
    mutex_unlock(&input_cache->cache_mutex);

    ATRACE_INT("keyboard_input_cache", input_cache->cache_cnt);
out:
    ATRACE_END();

    return ret;
}

int xiaomi_keyboard_cache_init(struct xiaomi_keyboard_cache_pdata *input_cache)
{
    input_cache->cache_read_pos = 0;
    input_cache->cache_write_pos = 0;
    input_cache->cache_cnt = 0;
    mutex_init(&input_cache->cache_mutex);
    INIT_WORK(&input_cache->cache_work, keyboard_cache_expire);
    input_cache->cache_wq = alloc_workqueue("nanosic-cache-queue",
        WQ_UNBOUND | WQ_HIGHPRI | WQ_CPU_INTENSIVE, 1);
#if LINUX_VERSION_CODE < KERNEL_VERSION(4, 14, 0)
    setup_timer(&input_cache->cache_timer, keyboard_cache_timer_callback, 0);
#else
    timer_setup(&input_cache->cache_timer, keyboard_cache_timer_callback, 0);
#endif
    MI_KB_LOG("cache init ok\n");

    return 0;
}

void xiaomi_keyboard_cache_deinit(struct xiaomi_keyboard_cache_pdata *input_cache)
{
    if (timer_pending(&input_cache->cache_timer))
    {
        del_timer(&input_cache->cache_timer);
    }
    MI_KB_LOG("cache release ok\n");
}

