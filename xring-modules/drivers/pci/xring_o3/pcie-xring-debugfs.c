// SPDX-License-Identifier: GPL-2.0-only
/*
 * Xring pcie aspm test module
 * Copyright (C) 2022-2023 XiaoMi, Inc.
 */

#include <linux/debugfs.h>
#include "pcie-xring.h"
#include "pcie-xring-interface.h"

#define BUFFER_SIZE 32

bool l0s_enable;
bool l1_enable;
bool l1ss_enable;
bool L11;
bool L12;

static inline void xring_pcie_config_clear_set_dword(struct pci_dev *pdev,
	int pos, u32 clear, u32 set)
{
	u32 val;

	pci_read_config_dword(pdev, pos, &val);
	val &= ~clear;
	val |= set;
	pci_write_config_dword(pdev, pos, val);
}

static bool xring_pcie_check_aspm_support(struct pci_dev *pdev, int ASPM_STATE)
{
	struct pci_dev *parent = pdev->bus->self;
	u32 val = 0;
	u32 offset = 0;

	switch (ASPM_STATE) {
	case PCI_EXP_LNKCTL_ASPM_L0S:
		offset = BIT(10);
		break;
	case PCI_EXP_LNKCTL_ASPM_L1:
		offset = BIT(11);
		break;
	}
	/* check parent supports L0s */
	if (parent) {
		u32 val2;

		pci_read_config_dword(parent, parent->pcie_cap + PCI_EXP_LNKCAP,
					&val);
		pci_read_config_dword(parent, parent->pcie_cap + PCI_EXP_LNKCTL,
					&val2);
		val = (val & offset) && (val2 & ASPM_STATE);
		if (!val) {
			dev_info(&pdev->dev,
				"Parent PCI device %02x:%02x.%01x does not support L0s\n",
				parent->bus->number,
				PCI_SLOT(parent->devfn),
				PCI_FUNC(parent->devfn));
			return false;
		}
	}
	pci_read_config_dword(pdev, pdev->pcie_cap + PCI_EXP_LNKCAP, &val);
	if (!(val & offset)) {
		dev_info(&pdev->dev,
			"PCI device %02x:%02x.%01x does not support L0s\n",
			pdev->bus->number,
			PCI_SLOT(pdev->devfn), PCI_FUNC(pdev->devfn));
		return true;
	}
	return true;
}

static void xring_pcie_config_l0s(struct pci_dev *pdev, bool enable)
{
	struct device *dev = &pdev->dev;
	u32 lnkctl_offset = pdev->pcie_cap + PCI_EXP_LNKCTL;
	int ret;

	dev_info(dev, "%s:PCI device %02x:%02x.%01x %s\n", __func__,
		pdev->bus->number, PCI_SLOT(pdev->devfn),
		PCI_FUNC(pdev->devfn), enable ? "enable" : "disable");
	if (enable) {
		ret = xring_pcie_check_aspm_support(pdev, PCI_EXP_LNKCTL_ASPM_L0S);
		if (!ret)
			return;
		xring_pcie_config_clear_set_dword(pdev, lnkctl_offset, 0,
			PCI_EXP_LNKCTL_ASPM_L0S);
	} else {
		xring_pcie_config_clear_set_dword(pdev, lnkctl_offset,
			PCI_EXP_LNKCTL_ASPM_L0S, 0);
	}
}

static void xring_pcie_config_l1(struct pci_dev *pdev, bool enable)
{
	struct device *dev = &pdev->dev;
	u32 lnkctl_offset = pdev->pcie_cap + PCI_EXP_LNKCTL;
	int ret;

	dev_info(dev, "%s:PCI device %02x:%02x.%01x %s\n", __func__,
		pdev->bus->number, PCI_SLOT(pdev->devfn),
		PCI_FUNC(pdev->devfn), enable ? "enable" : "disable");
	if (enable) {
		ret = xring_pcie_check_aspm_support(pdev, PCI_EXP_LNKCTL_ASPM_L1);
		if (!ret)
			return;
		xring_pcie_config_clear_set_dword(pdev, lnkctl_offset, 0,
			PCI_EXP_LNKCTL_ASPM_L1);
	} else {
		xring_pcie_config_clear_set_dword(pdev, lnkctl_offset,
			PCI_EXP_LNKCTL_ASPM_L1, 0);
	}
}

static void xring_pcie_config_l1ss(struct pci_dev *pdev, bool enable)
{
	struct device *dev = &pdev->dev;
	u32 val;
	u32 l1ss_cap_id_offset, l1ss_ctl1_offset;

	dev_info(dev, "%s:PCI device %02x:%02x.%01x %s\n", __func__,
		 pdev->bus->number, PCI_SLOT(pdev->devfn),
		PCI_FUNC(pdev->devfn), enable ? "enable" : "disable");
	l1ss_cap_id_offset = pci_find_ext_capability(pdev, PCI_EXT_CAP_ID_L1SS);
	if (!l1ss_cap_id_offset) {
		dev_info(dev,
			"PCI device %02x:%02x.%01x could not find L1ss capability register\n",
			pdev->bus->number, PCI_SLOT(pdev->devfn),
			PCI_FUNC(pdev->devfn));
		return;
	}
	l1ss_ctl1_offset = l1ss_cap_id_offset + PCI_L1SS_CTL1;
	if (enable) {
		val = PCI_L1SS_CTL1_ASPM_L1_2 | PCI_L1SS_CTL1_ASPM_L1_1;
		if (!L12)
			val &= ~PCI_L1SS_CTL1_ASPM_L1_2;
		if (!L11)
			val &= ~PCI_L1SS_CTL1_ASPM_L1_1;
		if (!L11 && !L12) {
			dev_info(dev, "%s failed, forget enable L1ss module param", __func__);
			return;
		}
		dev_info(dev, "%s success, L11:%d, L12:%d", __func__, L11, L12);
		xring_pcie_config_clear_set_dword(pdev, l1ss_ctl1_offset,
			PCI_L1SS_CTL1_ASPM_L1_1 | PCI_L1SS_CTL1_ASPM_L1_2,
			val);
	} else {
		xring_pcie_config_clear_set_dword(pdev, l1ss_ctl1_offset,
			PCI_L1SS_CTL1_ASPM_L1_1 | PCI_L1SS_CTL1_ASPM_L1_2, 0);
	}
	pci_read_config_dword(pdev, l1ss_ctl1_offset, &val);
	dev_info(dev, "L1SUB_CONTROL1:0x%x\n", val);
}

static void xring_pcie_check_l1ss_state(struct platform_device *dev)
{
	struct xring_pcie *xring_pcie = platform_get_drvdata(dev);
	u32 val = 0;

	val = readl(xring_pcie->pci_ctrl + PCIE_CTRL_SII_PWR_MGM_2);
	if (val & PCIE_CTRL_SII_PWR_MGM_2_PM_LINKST_IN_L1SUB_MASK) {
		val = readl(xring_pcie->pcie_phy + PCIE_PHY_CTL0_MAC_PHY);
		if ((val & (1 << PCIE_PHY_CTL0_MAC_PHY_CTL0_MAC_PHY_TXCOMMONMODE_DISABLE_SHIFT)))
			dev_info(xring_pcie->pci->dev, "PCIe in L1.2 state");
		else
			dev_info(xring_pcie->pci->dev, "PCIe in L1.1 state");
	} else
		dev_info(xring_pcie->pci->dev, "Pcie not in L1ss\n");
}

static int xring_pcie_config_l1ss_enable(struct pci_dev *pdev, void *dev)
{
	xring_pcie_config_l1ss(pdev, l1ss_enable);
	return 0;
}

static void xring_pcie_config_l1ss_enable_all_device(struct xring_pcie *xring_pcie, bool enable)
{
	struct pci_bus *bus = pci_find_bus(xring_pcie->port_num, 0);

	if (bus) {
		l1ss_enable = enable;
		pci_walk_bus(bus, xring_pcie_config_l1ss_enable, xring_pcie);
	} else {
		dev_err(xring_pcie->pci->dev, "can not find bus>>>>%s\n", __func__);
	}
}

static int xring_pcie_config_l1_enable(struct pci_dev *pdev, void *dev)
{
	xring_pcie_config_l1(pdev, l1_enable);
	return 0;
}

static void xring_pcie_config_l1_enable_all_device(struct xring_pcie *xring_pcie, bool enable)
{
	struct pci_bus *bus = pci_find_bus(xring_pcie->port_num, 0);

	if (bus) {
		l1_enable = enable;
		pci_walk_bus(bus, xring_pcie_config_l1_enable, xring_pcie);
	} else {
		dev_err(xring_pcie->pci->dev, "can not find bus>>>>%s\n", __func__);
	}
}

static int xring_pcie_config_l0s_enable(struct pci_dev *pdev, void *dev)
{
	xring_pcie_config_l0s(pdev, l0s_enable);
	return 0;
}

static void xring_pcie_config_l0s_enable_all_device(struct xring_pcie *xring_pcie, bool enable)
{
	u8 offset = dw_pcie_find_capability(xring_pcie->pci, PCI_CAP_ID_EXP);
	u32 val = 0;
	struct pci_bus *bus = pci_find_bus(xring_pcie->port_num, 0);

	dw_pcie_dbi_ro_wr_en(xring_pcie->pci);
	val = dw_pcie_readl_dbi(xring_pcie->pci, offset + PCI_EXP_LNKCAP);
	if (!(val & PCI_EXP_LNKCAP_ASPM_L0S)) {
		val |= PCI_EXP_LNKCAP_ASPM_L0S;
		dev_info(xring_pcie->pci->dev, "need set l0s support");
		dw_pcie_writel_dbi(xring_pcie->pci, offset + PCI_EXP_LNKCAP, val);
	}
	dw_pcie_dbi_ro_wr_dis(xring_pcie->pci);
	if (bus) {
		l0s_enable = enable;
		pci_walk_bus(bus, xring_pcie_config_l0s_enable, xring_pcie);
	} else {
		dev_err(xring_pcie->pci->dev, "can not find bus>>>>%s\n", __func__);
	}
}

static ssize_t aspm_control_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;
	u8 offset = dw_pcie_find_capability(xring_pcie->pci, PCI_CAP_ID_EXP);
	u32 val;

	val = dw_pcie_readl_dbi(xring_pcie->pci, offset + PCI_EXP_LNKCTL);

	dev_info(xring_pcie->dev, "aspm_state:%d\n", val & PCI_EXP_LNKCTL_ASPMC);
	dev_info(xring_pcie->dev, "0:disabled; 1:L0s; 2:L1; 3:L0s and L1;\n");

	return 0;
}

static int xring_pcie_parse_user_buf(struct xring_pcie *xring_pcie, const char __user *user_buf, size_t count)
{
	int val;
	char content[BUFFER_SIZE];

	if (copy_from_user(content, user_buf, count))
		return -EFAULT;

	content[count] = '\0';
	if (kstrtou32(content, 0, &val) < 0) {
		dev_err(xring_pcie->dev, "%s: %d unexpect.\n", __func__, val);
		return -EFAULT;
	}

	return val;
}

static int aspm_control(struct platform_device *dev, int mode)
{
	struct xring_pcie *xring_pcie = platform_get_drvdata(dev);

	switch (mode) {
	case 0:
		l0s_enable = 0;
		l1_enable = 0;
		break;
	case 1:
		l0s_enable = 1;
		l1_enable = 0;
		break;
	case 2:
		l0s_enable = 0;
		l1_enable = 1;
		break;
	case 3:
		l0s_enable = 1;
		l1_enable = 1;
		break;
	default:
		pr_err("%s: %d unexpect.\n", __func__, mode);
		return -EFAULT;
	}

	xring_pcie_config_l1_enable_all_device(xring_pcie, l1_enable);
	xring_pcie_config_l0s_enable_all_device(xring_pcie, l0s_enable);

	return 0;
}

static ssize_t aspm_control_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;
	int val;

	val = xring_pcie_parse_user_buf(xring_pcie, user_buf, count);
	if (val < 0)
		return val;

	aspm_control(to_platform_device(xring_pcie->dev), val);

	return count;
}

static ssize_t l1ss_control_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;
	struct dw_pcie *pci = xring_pcie->pci;
	u8 offset = dw_pcie_find_ext_capability(pci, PCI_EXT_CAP_ID_L1SS);
	u32 val, l1ss_state;
	u32 l1ss_mask = PCI_L1SS_CTL1_ASPM_L1_2 | PCI_L1SS_CTL1_ASPM_L1_1;

	val = dw_pcie_readl_dbi(pci, offset + PCI_L1SS_CTL1);
	l1ss_state = (val & l1ss_mask) >> 2;

	dev_info(xring_pcie->dev, "L1ss enable state:%d\n", val & PCI_EXP_LNKCTL_ASPMC);
	dev_info(xring_pcie->dev, "0:disabled; 1:L1.2; 2:L1.1; 3:L1.1 and L1.2;\n");

	xring_pcie_check_l1ss_state(to_platform_device(xring_pcie->dev));

	return 0;
}

static void xring_pcie_setup_l1ss(struct platform_device *dev, int mode)
{
	struct xring_pcie *xring_pcie = platform_get_drvdata(dev);

	L12 = 0;
	L11 = 1;

	switch (mode) {
	case 0:
		L12 = 0;
		L11 = 0;
		break;
	case 1:
		L12 = 1;
		L11 = 0;
		break;
	case 2:
		L12 = 0;
		L11 = 1;
		break;
	case 3:
		L12 = 1;
		L11 = 1;
		break;
	default:
		dev_err(xring_pcie->dev, "%s: %d unexpect.\n", __func__, mode);
	}

	if (l1_enable) {
		xring_pcie_config_l1_enable_all_device(xring_pcie, 0);
		xring_pcie_config_l1ss_enable_all_device(xring_pcie, L12 | L11);
		xring_pcie_config_l1_enable_all_device(xring_pcie, 1);
	} else {
		xring_pcie_config_l1ss_enable_all_device(xring_pcie, L12 | L11);
	}
}

static ssize_t l1ss_control_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;
	int val;

	val = xring_pcie_parse_user_buf(xring_pcie, user_buf, count);
	if (val < 0)
		return val;

	xring_pcie_setup_l1ss(to_platform_device(xring_pcie->dev), val);

	return count;
}

static ssize_t link_info_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;

	dw_pcie_get_ltssm(xring_pcie->pci);

	return 0;
}

static ssize_t hot_reset_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;

	dev_info(xring_pcie->dev, "set hot reset: 1: trigger hot reset, 0: exit from hot reset\n");

	return 0;
}

static ssize_t hot_reset_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	struct xring_pcie *xring_pcie = file->private_data;
	int val;

	val = xring_pcie_parse_user_buf(xring_pcie, user_buf, count);
	if (val < 0)
		return val;

	if (val)
		xring_pcie_hot_reset(xring_pcie, true);
	else
		xring_pcie_hot_reset(xring_pcie, false);

	return count;
}

static ssize_t power_on_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	pr_info("echo [port_num] > power_on\n");

	return 0;
}

static ssize_t power_on_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	int val;
	char content[BUFFER_SIZE];

	if (copy_from_user(content, user_buf, count))
		return -EFAULT;

	content[count] = '\0';
	if (kstrtou32(content, 0, &val) < 0) {
		pr_info("%s: %d unexpect.\n", __func__, val);
		return -EFAULT;
	}

	xring_pcie_probe_port_by_port(val);

	return count;
}

static ssize_t power_off_read(struct file *file, char __user *user_buf, size_t count, loff_t *ppos)
{
	pr_info("echo [port_num] > power_off\n");

	return 0;
}

static ssize_t power_off_write(struct file *file, const char __user *user_buf, size_t count, loff_t *ppos)
{
	int val;
	char content[BUFFER_SIZE];

	if (copy_from_user(content, user_buf, count))
		return -EFAULT;

	content[count] = '\0';
	if (kstrtou32(content, 0, &val) < 0) {
		pr_info("%s: %d unexpect.\n", __func__, val);
		return -EFAULT;
	}

	xring_pcie_remove_port_by_port(val);

	return count;
};

static const struct file_operations aspm_control_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = aspm_control_read,
	.write = aspm_control_write,
};

static const struct file_operations l1ss_control_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = l1ss_control_read,
	.write = l1ss_control_write,
};

static const struct file_operations link_info_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = link_info_read,
};

static const struct file_operations hot_reset_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = hot_reset_read,
	.write = hot_reset_write,
};

static const struct file_operations power_on_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = power_on_read,
	.write = power_on_write,
};

static const struct file_operations power_off_fops = {
	.owner = THIS_MODULE,
	.open = simple_open,
	.read = power_off_read,
	.write = power_off_write,
};

int xring_pcie_create_debugfs(struct xring_pcie *xring_pcie)
{
	struct device *dev = xring_pcie->dev;
	struct dentry *power_on;
	struct dentry *power_off;

	xring_pcie->pcie_debugfs = debugfs_lookup("pcie_debugfs", NULL);
	if (IS_ERR_OR_NULL(xring_pcie->pcie_debugfs)) {
		dev_dbg(dev, "fail to lookup the pcie_debugfs dir for debugfs,create one\n");

		xring_pcie->pcie_debugfs = debugfs_create_dir("pcie_debugfs", NULL);
		if (IS_ERR_OR_NULL(xring_pcie->pcie_debugfs)) {
			dev_err(dev, "fail to create the pcie_debugfs dir for debugfs\n");
			return -ENOMEM;
		}
	}

	power_on = debugfs_lookup("power_on", xring_pcie->pcie_debugfs);
	if (IS_ERR_OR_NULL(power_on)) {
		dev_dbg(dev, "fail to lookup the power_on dir for debugfs,create one\n");

		power_on = debugfs_create_file("power_on", 0644, xring_pcie->pcie_debugfs, NULL, &power_on_fops);
		if (!power_on)
			dev_err(dev, "create power_on file failed\n");
	}

	power_off = debugfs_lookup("power_off", xring_pcie->pcie_debugfs);
	if (IS_ERR_OR_NULL(power_off)) {
		dev_dbg(dev, "fail to lookup the power_off dir for debugfs,create one\n");

		power_off = debugfs_create_file("power_off", 0644, xring_pcie->pcie_debugfs, NULL, &power_off_fops);
		if (!power_off)
			dev_err(dev, "create power_off file failed\n");
	}

	xring_pcie->debugfs = debugfs_create_dir(dev_name(dev), xring_pcie->pcie_debugfs);
	if (!xring_pcie->debugfs)
		return -ENOMEM;

	xring_pcie->aspm_control = debugfs_create_file("aspm_control", 0644,
					xring_pcie->debugfs, xring_pcie, &aspm_control_fops);
	if (!xring_pcie->aspm_control)
		dev_err(dev, "create aspm_control file failed\n");

	xring_pcie->l1ss_control = debugfs_create_file("l1ss_control", 0644,
					xring_pcie->debugfs, xring_pcie, &l1ss_control_fops);
	if (!xring_pcie->l1ss_control)
		dev_err(xring_pcie->dev, "create l1ss_control file failed\n");

	xring_pcie->link_info = debugfs_create_file("link_info", 0444, xring_pcie->debugfs, xring_pcie, &link_info_fops);
	if (!xring_pcie->link_info)
		dev_err(xring_pcie->dev, "create link_info file failed\n");

	xring_pcie->hot_reset = debugfs_create_file("hot_reset", 0644, xring_pcie->debugfs, xring_pcie, &hot_reset_fops);
	if (!xring_pcie->hot_reset)
		dev_err(xring_pcie->dev, "create hot_reset file failed\n");

	return 0;
}

void xring_pcie_remove_debugfs(struct xring_pcie *xring_pcie)
{
	debugfs_remove_recursive(xring_pcie->debugfs);
}

MODULE_LICENSE("GPL v2");
