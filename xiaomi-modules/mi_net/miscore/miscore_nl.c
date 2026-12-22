#include <linux/version.h>
#include <linux/kernel.h>
#include <net/netlink.h>
#include <net/genetlink.h>
#include <linux/module.h>
#include <linux/socket.h>
#include <linux/types.h>
#include "miscore_nl.h"
#include "miscore_main.h"

#define MISCORE_NETLINK_NAME "nl_miscore"
#define MISCORE_NETLINK_VERSION 1

static int miscore_nl_cmd_msg_handle(struct sk_buff *skb, struct genl_info *info);
static int s_portid = 0;

static struct genl_ops miscore_nl_ops[] = {
	{
		.cmd = MISCORE_CMD_CONFIG_DL,
		.validate = GENL_DONT_VALIDATE_STRICT | GENL_DONT_VALIDATE_DUMP,
		.doit = miscore_nl_cmd_msg_handle,
		.flags = GENL_ADMIN_PERM,
	},
};

static struct genl_family miscore_nl_family __ro_after_init = {
	.name       = MISCORE_NETLINK_NAME,
	.version    = MISCORE_NETLINK_VERSION,
	.maxattr    = MISCORE_ATTR_MAX,
	.module		= THIS_MODULE,
	.ops		= miscore_nl_ops,
	.n_ops		= ARRAY_SIZE(miscore_nl_ops),
	#if (LINUX_VERSION_CODE > KERNEL_VERSION(6, 1, 0))
	.resv_start_op	= MISCORE_CMD_MAX + 1,
	#endif
};

static int miscore_nl_cmd_msg_handle(struct sk_buff *skb, struct genl_info *info)
{
	struct nlmsghdr *nlhdr;
	struct genlmsghdr *genlhdr;
	struct nlattr *attr;

	nlhdr = nlmsg_hdr(skb);
	genlhdr = nlmsg_data(nlhdr);
	attr = (struct nlattr*)(genlhdr + 1);

	if (nlhdr->nlmsg_type != miscore_nl_family.id) {
		MISCORE_INFO("nlmsg_type error：user_id=%d, kernel_id=%d\n", nlhdr->nlmsg_type, miscore_nl_family.id);
		return -EINVAL;
	}

	if (READ_ONCE(s_portid) != nlhdr->nlmsg_pid) {
		MISCORE_INFO("update portid:new=%d,old=%d\n", nlhdr->nlmsg_pid, READ_ONCE(s_portid));
		WRITE_ONCE(s_portid, nlhdr->nlmsg_pid);
	}

	if (genlhdr->cmd != MISCORE_CMD_CONFIG_DL) {
		MISCORE_INFO("unknown cmd:%d\n", genlhdr->cmd);
		return -EINVAL;
	}

	switch (attr->nla_type) {
		case MISOCRE_ATTR_SCORE_ENABLE:
			miscore_handle_score_enable(attr);
			break;
		case MISCORE_ATTR_FOREGROUND_APP:
			miscore_handle_foreground_app(attr);
			break;
		case MISCORE_ATTR_LINK_CHANGE:
			miscore_handle_link_change(attr);
			break;
		case MISCORE_ATTR_PERIOD_CHANGE:
			miscore_handle_period_change(attr);
			break;
		default:
			MISCORE_DEBUG("unknown attr:%d\n", attr->nla_type);
	}
	return 0;
}

int miscore_nl_send_msg(void *data, int len, u8 cmd, u8 attr)
{
	struct sk_buff *skb;
	void *hdr;

	if (!READ_ONCE(s_portid)) {
		MISCORE_DEBUG("portid is 0\n");
		return -EINVAL;
	}

	skb = genlmsg_new(nla_total_size(len), GFP_ATOMIC);
	if (!skb)
		return -ENOMEM;

	hdr = genlmsg_put(skb, READ_ONCE(s_portid), 0, &miscore_nl_family, 0, cmd);
	if (!hdr)
		goto out_free;

	if (nla_put(skb, attr, len, data))
		goto out_cancel;

	genlmsg_end(skb, hdr);

	return genlmsg_unicast(&init_net, skb, READ_ONCE(s_portid));

out_cancel:
	genlmsg_cancel(skb, hdr);
out_free:
	nlmsg_free(skb);
 	return -EMSGSIZE;
}

extern int miscore_nl_init(void)
{
	int ret = 0;
	ret = genl_register_family(&miscore_nl_family);
	if (ret) {
		MISCORE_INFO("register miscore_nl_family fail, ret=%d\n", ret);
	} else {
		MISCORE_INFO("register miscore_nl_family success, familyid=%d\n", miscore_nl_family.id);
	}

	return ret;
}

extern void miscore_nl_exit(void)
{
	genl_unregister_family(&miscore_nl_family);
	return;
}