#include "xiaomi_keyboard.h"
#include "xiaomi_keyboard_macro.h"
#include "xiaomi_keyboard_chardev.h"
#include "xiaomi_keyboard_trace.h"

static bool initial = false;

#define CHARDEV_MAX_DEVICES 1

extern ssize_t xiaomi_keyboard_data_write(const void *user_buf, size_t count);

/*已open()的客户端列表,支持多应用open()*/
static LIST_HEAD(client_registry);
static DEFINE_MUTEX(client_registry_mutex);

#define client_of(__n) container_of(__n, chardev_client, registry_node)

static int chardev_client_register(chardev_client *client)
{
    struct list_head *node = NULL;
    int found = 0;
    int ret = 0;

    if (IS_ERR(client))
        return -EINVAL;

    mutex_lock(&client_registry_mutex);

    list_for_each(node, &client_registry)
    {
        if (client_of(node) == client)
        {
            found = 1;
            break;
        }
    }
    /* Step 2: Link in if not there yet */
    if (found)
    {
        MI_KB_ERR("already registered %p\n", client);
        ret = -EEXIST;
        goto _exit;
    }

    MI_KB_DEBUG("Registering new client %p\n", client);
    list_add_tail(&client->registry_node, &client_registry);

_exit:
    mutex_unlock(&client_registry_mutex);

    return ret;
}

static int chardev_client_deregister(chardev_client *client)
{
    struct list_head *node = NULL;
    int found = 0;
    int ret = 0;

    if (IS_ERR(client))
        return -EINVAL;

    mutex_lock(&client_registry_mutex);

    list_for_each(node, &client_registry)
    {
        if (client_of(node) == client)
        {
            found = 1;
            break;
        }
    }

    /* Step 2: Unlink if found */
    if (!found)
    {
        MI_KB_DEBUG("Can't find registered client %p\n", client);
        ret = -ENODEV;
        goto _exit;
    }

    MI_KB_DEBUG("Deregistering client %p\n", client);
    list_del(&client->registry_node);
    kfree(client);

_exit:
    mutex_unlock(&client_registry_mutex);

    return ret;
}

int chardev_client_write(char *data, int datalen)
{
    struct list_head *node = NULL;
    chardev_client *client = NULL;
    int ret = 0;
    __u8 pos;
    int length;

    ATRACE_BEGIN(__func__);

    if (!data || datalen <= 0)
    {
        ret = -1;
        goto out;
    }

    if (!initial)
    {
        ret = -1;
        goto out;
    }

    mutex_lock(&client_registry_mutex);

    list_for_each(node, &client_registry)
    {
        client = client_of(node);
        if (IS_ERR(client))
            continue;
        pos = (client->write_pos + 1) % MY_BUFFERSIZE;
        MI_KB_DEBUG("current write_pos %d\n", pos);
        if (pos != client->read_pos)
        {
            length = datalen > DATA_LENGTH_READ ? DATA_LENGTH_READ : datalen;
            memcpy(client->buffer[pos].data, data, length);
            client->buffer[pos].datalen = length;
            MI_KB_DEBUG("current length %d\n", length);
            client->write_pos = pos;
            wake_up_interruptible(&client->waitq);
            MI_KB_DEBUG("update write_pos %d\n", client->write_pos);
        }
        else
        {
            MI_KB_DEBUG("Output queue is full\n");
        }
    }

    mutex_unlock(&client_registry_mutex);

out:
    ATRACE_END();

    return ret;
}

static int chardev_fops_open(struct inode *inode, struct file *file)
{
    chardev_client *client = kzalloc(sizeof(chardev_client), GFP_KERNEL);

    if (!client)
        return -ENOMEM;

    client->read_pos = 0;
    client->write_pos = 0;
    client->exit = false;
    init_waitqueue_head(&client->waitq);
    mutex_init(&client->read_mutex);
    chardev_client_register(client);

    file->private_data = (void *)client;

    try_module_get(THIS_MODULE);
    MI_KB_LOG("chardev_fops_open\n");

    return 0;
}

static ssize_t chardev_fops_read(struct file *file, char __user *user, size_t size, loff_t *loff)
{
    my_buffer *buf = NULL;
    int retval = 0;
    uint8_t read_pos;
    int length;

    chardev_client *client = (chardev_client *)file->private_data;
    if (!client)
        return -EFAULT;

    /*一个client同一时刻只支持一个thread去read process*/
    mutex_lock(&client->read_mutex);

    retval = wait_event_interruptible(client->waitq, ((client->read_pos != client->write_pos) || client->exit == true));
    if (signal_pending(current))
    {
        retval = -ERESTARTSYS;
        MI_KB_LOG("wake up by restart signal %d\n", retval);
        mutex_unlock(&client->read_mutex);
        return retval;
    }

    MI_KB_DEBUG("retval %d\n", retval);

    mutex_lock(&client_registry_mutex);

    if (client->exit == true)
    {
        MI_KB_LOG("wake up by exit signal\n");
        retval = -ENODATA;
        goto _out;
    }

    read_pos = (client->read_pos + 1) % MY_BUFFERSIZE;

    MI_KB_DEBUG("current read_pos %d\n", read_pos);

    buf = &client->buffer[read_pos];

    if (buf->datalen <= 0)
        goto _out;

    MI_KB_DEBUG("datalen %d , size %zu\n", buf->datalen, size);

    length = buf->datalen > size ? size : buf->datalen;
    MI_KB_DEBUG("length %d\n", length);

    if (copy_to_user(user, buf->data, length))
    {
        /*Partial buffer consumption*/
        retval = -EFAULT;
        goto _out;
    }

    client->read_pos = read_pos;

    retval = length;

_out:
    mutex_unlock(&client_registry_mutex);
    /*size_t 使用%zu进行打印*/
    MI_KB_DEBUG("retval %d\n", retval);

    mutex_unlock(&client->read_mutex);

    return retval;
}

static ssize_t chardev_fops_write(struct file *file, const char __user *user, size_t size, loff_t *loff)
{
    char data[DATA_LENGTH_WRITE] = {0};
    int ret = 0;
    unsigned long copy = 0;
    chardev_client *client = (chardev_client *)file->private_data;
    if (!client)
        return -EINVAL;

    copy = min(size, (size_t)DATA_LENGTH_WRITE);

    if (copy_from_user(data, user, copy))
    {
        return -EFAULT;
    }

    MI_KB_LOG("chardev_fops_write %s\n", data);
    rawdata_show("write cmd", data, copy);

    if (copy != DATA_LENGTH_WRITE)
        return copy;

    ret = xiaomi_keyboard_data_write(data, copy);
    if(data[4]  == 0x80 && data[5] == 0x38 && data[6] == 0x21 && data[7] == 0x01 && data[8] == 0x00)
    {
        MI_KB_LOG("Disable TouchPad!");
        xiaomi_keyboard_touchpad_packet_recovery();
    }
    return ret;
}

static int chardev_fops_release(struct inode *inode, struct file *file)
{
    chardev_client *client = (chardev_client *)file->private_data;
    if (!client)
        return -EINVAL;

    chardev_client_deregister(client);

    module_put(THIS_MODULE);

    file->private_data = NULL;

    MI_KB_LOG("chardev_fops_release\n");

    return 0;
}

static struct file_operations keyboard_fops = {
    .owner = THIS_MODULE,
    .open = chardev_fops_open,
    .release = chardev_fops_release,
    .write = chardev_fops_write,
    .read = chardev_fops_read,
};

int xiaomi_keyboard_chardev_init(struct class *class, struct xiaomi_keyboard_chardev_pdata *chardev_pdata)
{
    int ret = 0;
    chardev_pdata->name = CHARDEV_NAME;
    chardev_pdata->fops = &keyboard_fops;

    chardev_pdata->keyboard_chardev_major = register_chrdev(0, chardev_pdata->name, chardev_pdata->fops);
    if (chardev_pdata->keyboard_chardev_major < 0)
    {
        ret = chardev_pdata->keyboard_chardev_major;
        goto err_major_create;
    }

    chardev_pdata->dev = device_create(class, NULL, MKDEV(chardev_pdata->keyboard_chardev_major, 0), NULL, "nanodev0");

    initial = true;
    MI_KB_LOG("xiaomi_keyboard_chardev_init success!");
    return ret;

    unregister_chrdev(chardev_pdata->keyboard_chardev_major, chardev_pdata->name);
err_major_create:
    return ret;
}

void xiaomi_keyboard_chardev_deinit(struct xiaomi_keyboard_chardev_pdata *chardev_pdata)
{
    unregister_chrdev(chardev_pdata->keyboard_chardev_major, chardev_pdata->name);
}
