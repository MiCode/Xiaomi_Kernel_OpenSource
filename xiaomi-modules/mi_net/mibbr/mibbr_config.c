#include <linux/proc_fs.h>
#include <linux/version.h>
#include <linux/string.h>
#include <linux/kstrtox.h>
#include "mibbr_config.h"
#include <linux/uidgid.h>
#include <linux/security.h>

#define BBR_UID_MAX_NUM 30
#define NULL_UID_STR "clear"

int bbr_uid_num = 0;
int bbr_uid_list[BBR_UID_MAX_NUM] = {0};
static char bbr_data[256] = "clear\n";
static struct proc_dir_entry *bbr_dir = NULL;
static struct proc_dir_entry *bbr_file = NULL;

bool is_mibbr_white_app(int uid) {
	int i;
	for (i = 0; i < bbr_uid_num; i++) {
		if (uid == bbr_uid_list[i]) {
			return true;
		}
	}

	return false;
}

int update_bbr_uid_list(void)
{
	int i = 0;
	char *token = NULL;
	char temp_bbr_data[256] = {0};
	char *cur = (char*)&temp_bbr_data;
	char* const delim = ",";

	memcpy(temp_bbr_data, bbr_data, strlen(bbr_data));
	memset(&bbr_uid_list, 0, sizeof(bbr_uid_list));
	if (strlen(bbr_data) == strlen(NULL_UID_STR) &&
		!memcmp(bbr_data, NULL_UID_STR, strlen(NULL_UID_STR))) {
		printk("mibbr:bbr uid is null");
		return 0;
	}

	while((token = strsep(&cur, delim))) {
		if (i >= BBR_UID_MAX_NUM) {
			break;
		}

		if(kstrtoint(token, 10, &bbr_uid_list[i]))
		{
			printk("mibbr:waning,uid error,token=%s", token);
			continue;
		}
		printk("mibbr:i=%d,uid=%d,token=%s,size=%lu\n",
		i, bbr_uid_list[i], token, strlen(token));
		i++;
	}

	return i;
}

static ssize_t bbr_file_read(struct file *file, char __user *buf, size_t count, loff_t *ppos) {
	ssize_t ret;
    ret = simple_read_from_buffer(buf, count, ppos, bbr_data, strlen(bbr_data));
	printk("mibbr:bbr_data=%s, len=%lu!\n", bbr_data, strlen(bbr_data));
	return ret;
}

static ssize_t bbr_file_write(struct file *file, const char __user *buf, size_t count, loff_t *ppos) {
    if (count >= sizeof(bbr_data))
        return -EINVAL;

    if (copy_from_user(bbr_data, buf, count))
        return -EFAULT;

    bbr_data[count] = '\0';
	printk("bbr_uid_update:%s,count=%lu\n", bbr_data, count);
	bbr_uid_num = update_bbr_uid_list();
    return count;
}

#if LINUX_VERSION_CODE >= KERNEL_VERSION(5, 6, 0)
static const struct proc_ops bbr_fops =
{
    .proc_read = bbr_file_read,
    .proc_write = bbr_file_write,
};
#else
static const struct file_operations bbr_fops = {
    .owner = THIS_MODULE,
    .read = bbr_file_read,
    .write = bbr_file_write,
};
#endif

int bbr_config_init(void)
{
	bbr_dir = proc_mkdir("mibbr", NULL);
	if (!bbr_dir) {
		printk("mibbr:create bbr_dir fail");
		return -1;
	}

	bbr_file = proc_create_data("config", 0666, bbr_dir, &bbr_fops, NULL);
		if (!bbr_file) {
			printk("mibbr: %s Fail to create file: bbr_file\n", __func__);
        return -1;
	}
	printk("mibbr:config file create success!");
	return 0;
}

void mibbr_config_exit(void)
{
	proc_remove(bbr_dir);
}