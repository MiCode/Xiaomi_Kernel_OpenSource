// SPDX-License-Identifier: GPL-2.0-or-later
/*
 *
 * Copyright (C) 2024-2025 XiaoMi, Inc.
 *
 */

#include <linux/debugfs.h>
#include <linux/fs.h>
#include <linux/genalloc.h>
#include <linux/iova.h>
#include <linux/io-pgtable.h>
#include <linux/kernel.h>
#include <linux/slab.h>
#include <linux/vmalloc.h>
#include <linux/version.h>
#include <asm-generic/errno-base.h>
#include <asm/pgtable.h>
#include <linux/kstrtox.h>
#include <asm/kvm_pkvm.h>

#include "arm_smmu_v3.h"
#include "xring-smmu-debugfs-kvm.h"
#include "dt-bindings/xring/platform-specific/smmu/smmu_hvc.h"

#define VM_NAME_LEN 16
#define BUF_LEN_MAX 256
#define XRING_LPAE_MAX_LEVELS 4
#ifndef UINT8_MAX
#define UINT8_MAX 0xFF
#endif

struct smmu_vm_debugfs_info {
	struct dentry *smmu_vm_dentry;
	struct dentry *smmu_dentry[SMMU_ID_MAX];
};

struct dfile_data {
	enum vm_id vm_id;
	enum smmu_id smmu_id;
};

static struct dfile_data d_data[VMID_MAX][SMMU_ID_MAX] = {
	{{VM_HOST, SMMU_MEDIA1}, {VM_HOST, SMMU_DPU}, {VM_HOST, SMMU_HSS2}, {VM_HOST, SMMU_GPU},
	 {VM_HOST, SMMU_PERI}, {VM_HOST, SMMU_MEDIA2}, {VM_HOST, SMMU_NPU}, {VM_HOST, SMMU_NPU_B}},
	{{VM_DRM, SMMU_MEDIA1}, {VM_DRM, SMMU_DPU}, {VM_DRM, SMMU_HSS2}, {VM_DRM, SMMU_GPU},
	 {VM_DRM, SMMU_PERI}, {VM_DRM, SMMU_MEDIA2}, {VM_DRM, SMMU_NPU}, {VM_DRM, SMMU_NPU_B}},
	{{VM_TEE, SMMU_MEDIA1}, {VM_TEE, SMMU_DPU}, {VM_TEE, SMMU_HSS2}, {VM_TEE, SMMU_GPU},
	 {VM_TEE, SMMU_PERI}, {VM_TEE, SMMU_MEDIA2}, {VM_TEE, SMMU_NPU}, {VM_TEE, SMMU_NPU_B}},
};

static struct dentry *root;

enum dump_cmd {
	DUMP_STE,
	DUMP_PGT,
	CMD_MAX,
};

const char *cmd_str[CMD_MAX] = {
	"ste",
	"pgt",
};

static enum dump_cmd cmd = CMD_MAX;
static u32 dump_sid;
static u64 dump_ipa;

static int xring_kvm_smmu_parse_cmd(char *cmdbuf)
{
	char *token, *cur = cmdbuf;
	char *delim = " ";
	int i, ret;

	token = strsep(&cur, delim);
	if (!token)
		return -EINVAL;

	for (i = 0; i < CMD_MAX; i++) {
		if (!strcmp(cmd_str[i], token))
			break;
	}

	if (i == CMD_MAX) {
		pr_err("Input parameter error\n");
		return -EINVAL;
	}

	token = strsep(&cur, delim);
	ret = kstrtou32(token, 0, &dump_sid);
	if (ret || dump_sid > UINT8_MAX) {
		pr_err("Failed to get sid string to number!\n");
		return -EINVAL;
	}

	if (i == DUMP_PGT) {
		token = strsep(&cur, delim);
		ret = kstrtoull(token, 0, &dump_ipa);
		if (ret) {
			pr_err("Failed to get ipa string to number!\n");
			return -EINVAL;
		}
	}

	cmd = i;

	return 0;
}


static ssize_t xring_kvm_smmu_strtab_debug_write(struct file *filp,
		const char __user *buf, size_t len, loff_t *off)
{
	char cmdbuf[BUF_LEN_MAX];
	int ret;

	if (!len || len >= BUF_LEN_MAX)
		return -EINVAL;

	if (copy_from_user(cmdbuf, buf, len))
		return -EFAULT;

	cmdbuf[len] = '\0';
	ret = xring_kvm_smmu_parse_cmd(cmdbuf);
	if (ret)
		return -EINVAL;

	pr_info("dump_cmd: %d, sid: %u ipa: %llx\n",
			cmd, dump_sid, dump_ipa);

	return len;
}

static int xring_kvm_smmu_dump_ste(enum vm_id vmid, enum smmu_id smmuid, u32 sid, u64 *ste)
{
	u64 *ste_va;
	phys_addr_t ste_pa;
	int ret;

	ste_va = (u64 *)get_zeroed_page(GFP_KERNEL);
	if (!ste_va) {
		pr_err("Failed to alloc page!\n");
		return -ENOMEM;
	}
	ste_pa = virt_to_phys(ste_va);
	ret = smmu_el2_mod_call(get_smmu_debugfs_hvc(), SMMU_HVC_DEBUGFS_GET_STE,
			vmid, smmuid, sid, ste_pa);
	if (ret) {
		pr_err("Failed to get ste!\n");
		goto out;
	}

	for (int i = 0; i < STRTAB_STE_DWORDS; i++)
		ste[i] = ste_va[i];

out:
	free_page((unsigned long)ste_va);
	return ret;
}

static int xring_kvm_smmu_dump_pgt(enum vm_id vmid, enum smmu_id smmuid, u32 sid, u64 ipa, u64 *pgt)
{
	u64 *pgt_va;
	phys_addr_t pgt_pa;
	int ret;

	pgt_va = (u64 *)get_zeroed_page(GFP_KERNEL);
	if (!pgt_va) {
		pr_err("Failed to alloc page!\n");
		return -ENOMEM;
	}
	pgt_pa = virt_to_phys(pgt_va);
	ret = smmu_el2_mod_call(get_smmu_debugfs_hvc(), SMMU_HVC_DEBUGFS_GET_PGT,
			vmid, smmuid, sid, ipa, pgt_pa);
	if (ret) {
		pr_err("Failed to get gpt!\n");
		goto out;
	}

	pgt[0] = pgt_va[0];
	for (int i = 0; i < pgt_va[0]; i++)
		pgt[i + 1] = pgt_va[i + 1];

out:
	free_page((unsigned long)pgt_va);
	return ret;
}

static ssize_t xring_kvm_smmu_strtab_debug_read(struct file *filp,
		char __user *buf, size_t len, loff_t *off)
{
	struct dfile_data *data = filp->f_inode->i_private;
	u64 ste[STRTAB_STE_DWORDS] = {};
	u64 pgt[XRING_LPAE_MAX_LEVELS + 1] = {};
	char strtab_buf[BUF_LEN_MAX], *cur = strtab_buf;
	int len_c, len_r = BUF_LEN_MAX;
	int ret;

	switch (cmd) {
	case DUMP_STE:
		ret = xring_kvm_smmu_dump_ste(data->vm_id, data->smmu_id, dump_sid, ste);
		if (ret) {
			pr_err("Failed to dump ste!\n");
			return -EINVAL;
		}
		len_c = snprintf(cur, len_r, "ste:\n");
		for (int i = 0; i < STRTAB_STE_DWORDS; i++) {
			cur = cur + len_c;
			len_r = len_r - len_c;
			len_c = snprintf(cur, len_r, "0x%016llx\n", ste[i]);
		}
		break;
	case DUMP_PGT:
		ret = xring_kvm_smmu_dump_pgt(data->vm_id, data->smmu_id, dump_sid, dump_ipa, pgt);
		if (ret) {
			pr_err("Failed to dump pgt!\n");
			return -EINVAL;
		}
		len_c = snprintf(cur, len_r, "pgt:\n");
		for (int i = 0; i < pgt[0]; i++) {
			cur = cur + len_c;
			len_r = len_r - len_c;
			len_c = snprintf(cur, len_r, "0x%016llx\n", pgt[i + 1]);
		}
		break;
	default:
		pr_err("Input parameter error\n");
		return -EINVAL;
	}

	return simple_read_from_buffer(buf, len, off, strtab_buf, BUF_LEN_MAX);
}

static const struct file_operations xring_kvm_smmu_strtab_debug_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_kvm_smmu_strtab_debug_read,
	.write = xring_kvm_smmu_strtab_debug_write,
};

static int xring_kvm_smmu_dump_sid(enum vm_id vmid, enum smmu_id smmuid, u32 *sids)
{
	u32 *sids_va;
	phys_addr_t sids_pa;
	int ret;

	sids_va = (u32 *)get_zeroed_page(GFP_KERNEL);
	if (!sids_va) {
		pr_err("Failed to alloc page!\n");
		return -ENOMEM;
	}
	sids_pa = virt_to_phys((void *)sids_va);
	ret = smmu_el2_mod_call(get_smmu_debugfs_hvc(), SMMU_HVC_DEBUGFS_GET_SID, vmid, smmuid, sids_pa);
	if (ret) {
		pr_err("Failed to get sid!\n");
		goto out;
	}

	sids[0] = sids_va[0];
	for (int i = 0; i < sids_va[0]; i++)
		sids[i + 1] = sids_va[i + 1];

out:
	free_page((unsigned long)sids_va);
	return ret;
}

static ssize_t xring_kvm_smmu_sid_debug_read(struct file *filp,
		char __user *buf, size_t len, loff_t *off)
{
	struct dfile_data *data = filp->f_inode->i_private;
	u32 sids[VM_SID_MAX + 1];
	char sidbuf[BUF_LEN_MAX], *cur = sidbuf;
	int len_c, len_r = BUF_LEN_MAX;
	int ret;

	ret = xring_kvm_smmu_dump_sid(data->vm_id, data->smmu_id, sids);
	if (ret)
		return -EINVAL;

	len_c = snprintf(cur, len_r, "sid: ");
	for (int i = 0; i < sids[0]; i++) {
		cur = cur + len_c;
		len_r = len_r - len_c;
		len_c = snprintf(cur, len_r, "%u ", sids[i + 1]);
	}
	cur = cur + len_c;
	len_r = len_r - len_c;
	snprintf(cur, len_r, "\n");

	return simple_read_from_buffer(buf, len, off, sidbuf, BUF_LEN_MAX);
}

static const struct file_operations xring_kvm_smmu_sid_debug_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = xring_kvm_smmu_sid_debug_read,
};

int xring_kvm_smmu_debugfs_init(struct hyp_smmu_vms *hyp_vms)
{
	struct smmu_vm_debugfs_info vmdt[VMID_MAX];
	struct dentry *strtab_dentry[VMID_MAX][SMMU_ID_MAX];
	struct dentry *sid_dentry[VMID_MAX][SMMU_ID_MAX];
	char name[VM_NAME_LEN];

	root = debugfs_create_dir("pkvm_smmu_debug", NULL);
	if (IS_ERR(root))
		return PTR_ERR(root);

	for (int i = 0; i < hyp_vms->vm_num; i++) {
		switch (i) {
		case VM_HOST:
			snprintf(name, sizeof(name), "host");
			break;
		case VM_DRM:
			snprintf(name, sizeof(name), "drm");
			break;
		case VM_TEE:
			snprintf(name, sizeof(name), "tee");
			break;
		default:
			snprintf(name, sizeof(name), "vm%d", i);
			break;
		}
		vmdt[i].smmu_vm_dentry = debugfs_create_dir(name, root);
		if (IS_ERR(vmdt[i].smmu_vm_dentry))
			return PTR_ERR(vmdt[i].smmu_vm_dentry);

		for (int j = 0; j < SMMU_ID_MAX; j++) {
			if (hyp_vms->vms[i].sid_num[j] != 0) {
				vmdt[i].smmu_dentry[j] = debugfs_create_dir(smmu_str[j], vmdt[i].smmu_vm_dentry);
				if (IS_ERR(vmdt[i].smmu_dentry[j]))
					return PTR_ERR(vmdt[i].smmu_dentry[j]);
				sid_dentry[i][j] = debugfs_create_file("sid", 0444, vmdt[i].smmu_dentry[j],
							&d_data[i][j], &xring_kvm_smmu_sid_debug_fops);
				if (IS_ERR(sid_dentry[i][j]))
					return PTR_ERR(sid_dentry[i][j]);
				strtab_dentry[i][j] = debugfs_create_file("strtab", 0644, vmdt[i].smmu_dentry[j],
							&d_data[i][j], &xring_kvm_smmu_strtab_debug_fops);
				if (IS_ERR(strtab_dentry[i][j]))
					return PTR_ERR(strtab_dentry[i][j]);
			}
		}
	}

	return 0;
}

void xring_kvm_smmu_debugfs_exit(void)
{
	debugfs_remove(root);
}
