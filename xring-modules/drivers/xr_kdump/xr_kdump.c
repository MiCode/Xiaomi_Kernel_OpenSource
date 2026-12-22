// SPDX-License-Identifier: GPL-2.0-or-later
/*
 * Copyright (C) 2023-2024 XiaoMi, Inc.
 *
 * Description: xr-kdump driver
 */

#define pr_fmt(fmt) "[xr_kdump]:%s:%d " fmt, __func__, __LINE__

#include <linux/version.h>
#include <linux/kernel.h>
#include <linux/device.h>
#include <linux/io.h>
#include <linux/of_platform.h>
#include <linux/of_reserved_mem.h>
#include <soc/xring/securelib/securec.h>
#include <soc/xring/dfx_switch.h>
#include <soc/xring/xr_kdump.h>
#include <linux/kprobes.h>
#include <linux/platform_device.h>
#include <linux/slab.h>
#include <linux/memblock.h>
#include <linux/mmzone.h>
#include <soc/xring/securelib/securec.h>
#include <dt-bindings/xring/platform-specific/dfx_memory_layout.h>
#include <linux/kobject.h>
#include <linux/mutex.h>
#include <linux/ioport.h>
#include <linux/string.h>
#include <linux/of_address.h>
#include "kernel_cma_618.h"

#define MAX_RESERVED_REGIONS 128
#define XR_KDUMP_CB_MAGIC 0xDEADBEEFDEADBEEF
#define XR_KDUMP_ENABLE 0x5A5A5A5A5A5A5A5A

#define CRC_SIZE 4
#define MAX_KDUMP_REGION_CNT 120

#define INVALID_STATUS 0x0
#define GET_REGION_INFO 0x11
#define DUMP_REGION_DATA 0x22
#define READ_REGION_DATA 0x33

#define LOAD_TYPE 0
#define NOTE_TYPE 1
#define SYSRAM_TYPE 2
#define NODUMP_TYPE 3
#define PRESENT_TYPE 4
#define RESERVED_TYPE 5

#define CHECK_SUM_WIDTH 32
#define LOW_32_BIT_MASK 0xffffffff

#pragma pack(4)
struct kd_region {
	u64 pbase_addr;
	u64 vbase_addr;
	u64 size;
	u64 type;
};

struct kd_header {
	u64 magic;
	u64 dfx_switch;
	u64 base_page_phys;
	u64 vmemmap_addr;
	u64 kimage_voffset;
	u64 vabits_actual_addr;
	u64 phys_offset;
	u64 virt_offset;
	u64 disk_offset;
	u64 disk_size;
	u32 pg_oem_reserved_1;
	u32 pg_slab;
	u32 pg_head;
	u32 pg_buddy;
	u32 pg_swapcache;
	u32 pg_swapbacked;
	u32 pg_lru;
	u32 reserved;
	u32 status;
	u32 region_cnt;
	struct kd_region kd_regions[MAX_KDUMP_REGION_CNT];
	u32 crc;
};
#pragma pack()

static struct kd_header __iomem *g_kd_header;
static DEFINE_MUTEX(kdump_header_lock);
static void kdump_update_crc(void);
static struct kobject *kdump_params_kobj;

static u64 kdump_read_u64_field(u64 __iomem *field_ptr)
{
	u64 val;

	mutex_lock(&kdump_header_lock);
	val = ioread64(field_ptr);
	mutex_unlock(&kdump_header_lock);
	return val;
}

static void kdump_update_u64_field(u64 __iomem *field_ptr, u64 value)
{
	mutex_lock(&kdump_header_lock);
	iowrite64(value, field_ptr);
	kdump_update_crc();
	mutex_unlock(&kdump_header_lock);
}

static ssize_t kdump_offset_show(struct kobject *kobj,
				 struct kobj_attribute *attr, char *buf)
{
	if (!g_kd_header)
		return -EIO;
	return sysfs_emit(buf, "%llu\n",
			  kdump_read_u64_field(&g_kd_header->disk_offset));
}
static ssize_t kdump_offset_store(struct kobject *kobj,
				  struct kobj_attribute *attr, const char *buf,
				  size_t count)
{
	u64 val;
	int ret = kstrtou64(buf, 0, &val);

	if (ret)
		return ret;
	if (!g_kd_header)
		return -EIO;

	kdump_update_u64_field(&g_kd_header->disk_offset, val);
	return count;
}
static ssize_t kdump_size_show(struct kobject *kobj,
			       struct kobj_attribute *attr, char *buf)
{
	if (!g_kd_header)
		return -EIO;
	return sysfs_emit(buf, "%llu\n",
			  kdump_read_u64_field(&g_kd_header->disk_size));
}
static ssize_t kdump_size_store(struct kobject *kobj,
				struct kobj_attribute *attr, const char *buf,
				size_t count)
{
	u64 val;
	int ret = kstrtou64(buf, 0, &val);

	if (ret)
		return ret;
	if (!g_kd_header)
		return -EIO;
	kdump_update_u64_field(&g_kd_header->disk_size, val);
	return count;
}
static struct kobj_attribute kdump_offset_attribute =
	__ATTR(kdump_offset, 0664, kdump_offset_show, kdump_offset_store);
static struct kobj_attribute kdump_size_attribute =
	__ATTR(kdump_size, 0664, kdump_size_show, kdump_size_store);
static struct attribute *attrs[] = {
	&kdump_offset_attribute.attr,
	&kdump_size_attribute.attr,
	NULL,
};
static struct attribute_group attr_group = {
	.attrs = attrs,
};

static int kdump_sysfs_create(void)
{
	int retval;

	kdump_params_kobj = kobject_create_and_add("xr_kdump", kernel_kobj);
	if (!kdump_params_kobj) {
		pr_err("kdump_params: Failed to create kobject\n");
		return -ENOMEM;
	}

	retval = sysfs_create_group(kdump_params_kobj, &attr_group);
	if (retval) {
		pr_err("kdump_params: Failed to create sysfs group\n");
		kobject_put(kdump_params_kobj);
		return retval;
	}
	return 0;
}

static void kdump_sysfs_remove(void)
{
	if (kdump_params_kobj) {
		kobject_put(kdump_params_kobj);
		kdump_params_kobj = NULL;
	}
}

typedef unsigned long (*kallsyms_lookup_name_t)(const char *name);
static kallsyms_lookup_name_t kallsym_lookup_name_func;

static kallsyms_lookup_name_t get_kallsym_lookup_name_addr(void)
{
	struct kprobe kallsym_kp = { .symbol_name = "kallsyms_lookup_name" };
	unsigned long addr;

	if (!register_kprobe(&kallsym_kp)) {
		addr = (unsigned long)kallsym_kp.addr;
		unregister_kprobe(&kallsym_kp);

		return (kallsyms_lookup_name_t)addr;
	}

	pr_err("kprobe kallsyms_lookup_name addr failed.\n");
	return NULL;
}

static void kdump_init_header(struct kd_header *header)
{
	header->magic = XR_KDUMP_CB_MAGIC;
	header->dfx_switch = (is_switch_on(SWITCH_KDUMP)) ? (XR_KDUMP_ENABLE) :
							    (0);
	header->region_cnt = 0;
	header->disk_offset = 0;
	header->disk_size = 0;
	header->crc = 0;
	header->status = INVALID_STATUS;
}

static u32 checksum32(u32 *addr, u32 count)
{
	u64 sum = 0;
	u32 left = 0;
	u32 i;

	while (count > (sizeof(u32) - 1)) {
		sum += *(addr++);
		count -= sizeof(u32);
	}

	if (count > 0) {
		left = 0;
		i = 0;
		while (i <= count) {
			*((u8 *)&left + i) = *((u8 *)addr + i);
			i++;
		}
		sum += left;
	}

	while (sum >> CHECK_SUM_WIDTH)
		sum = (sum & LOW_32_BIT_MASK) + (sum >> CHECK_SUM_WIDTH);

	return (~sum);
}

static void kdump_update_crc(void)
{
	struct kd_header *local_header;
	u32 crc;

	if (!g_kd_header)
		return;

	local_header = kzalloc(sizeof(*local_header), GFP_KERNEL);
	if (!local_header)
		return;

	memcpy_fromio(local_header, g_kd_header, sizeof(*local_header));
	local_header->crc = 0;
	crc = checksum32((u32 *)local_header, sizeof(*local_header) - CRC_SIZE);
	iowrite32(crc, &g_kd_header->crc);
	kfree(local_header);
}

static int page_virt_to_phys(u64 virt_addr, u64 *phys_addr)
{
	pgd_t *pgd;
	p4d_t *p4dp;
	pud_t *pud;
	pmd_t *pmd;
	struct mm_struct *init_mm =
		(struct mm_struct *)kallsym_lookup_name_func("init_mm");

	pgd = pgd_offset(init_mm, virt_addr);
	if (pgd_none(*pgd) || pgd_bad(*pgd)) {
		pr_err("bad pgd\n");
		return -1;
	}

	p4dp = p4d_offset(pgd, virt_addr);
	if (p4d_none(*p4dp) || p4d_bad(*p4dp)) {
		pr_err("bad p4dp\n");
		return -1;
	}

	pud = pud_offset(p4dp, virt_addr);
	if (pud_none(*pud) || pud_bad(*pud)) {
		pr_err("bad pud\n");
		return -1;
	}

	pmd = pmd_offset(pud, virt_addr);
	if (pmd_none(*pmd)) {
		pr_err("bad pmd\n");
		return -1;
	}

	*phys_addr = __pmd_to_phys(*pmd) | (virt_addr & ~PMD_MASK);
	return 0;
}

static int kdump_register_region(const struct kd_region *region,
				 struct kd_header *header)
{
	struct kd_region *cur_region;
	int region_cnt = header->region_cnt;

	if (region_cnt >= MAX_KDUMP_REGION_CNT) {
		pr_err("kdump header region count too large\n");
		return -1;
	}

	cur_region = &header->kd_regions[region_cnt];
	header->region_cnt++;
	cur_region->pbase_addr = region->pbase_addr;
	cur_region->vbase_addr = region->vbase_addr;
	cur_region->size = region->size;
	cur_region->type = region->type;

	return 0;
}

static int kdump_get_base_page_info(struct kd_header *header)
{
	struct page *page;
	int sec_nr;
	struct memblock *memblock;

	memblock = (struct memblock *)kallsym_lookup_name_func("memblock");
	sec_nr = pfn_to_section_nr(memblock->memory.regions[0].base >>
				   PAGE_SHIFT);
	page = pfn_to_page(section_nr_to_pfn(sec_nr));
	return page_virt_to_phys((u64)page, &header->base_page_phys);
}

static u64 local_kaslr_offset(void)
{
	u64 text_value;

	text_value = (u64)kallsym_lookup_name_func("_text");
	return text_value - KIMAGE_VADDR;
}

static void kdump_get_kernel_para(struct kd_header *header)
{
	struct memblock *memblock;

	memblock = (struct memblock *)kallsym_lookup_name_func("memblock");
	header->vmemmap_addr = (u64)vmemmap;
	header->kimage_voffset = (u64)kimage_voffset;
	header->phys_offset = (u64)memblock->memory.regions[0].base;
	header->virt_offset = local_kaslr_offset();
	header->vabits_actual_addr = (u64)VA_BITS;
	header->pg_oem_reserved_1 = PG_oem_reserved_1;
	header->pg_buddy = PGTY_buddy;
	header->pg_slab = PGTY_slab;
	header->pg_head = PG_head;
	header->pg_lru = PG_lru;
	header->pg_swapbacked = PG_swapbacked;
	header->pg_swapcache = PG_swapcache;
}

#if (KERNEL_VERSION(6, 18, 0) < LINUX_VERSION_CODE)
static int kdump_register_cma_region(struct kd_header *header)
{
	struct cma *cma_areas_ptr = NULL;
	unsigned int *cma_area_count_ptr = NULL;
	int i, j;
	int ret;

	cma_areas_ptr = (struct cma *)kallsym_lookup_name_func("cma_areas");
	cma_area_count_ptr =
		(unsigned int *)kallsym_lookup_name_func("cma_area_count");

	if (!cma_areas_ptr || !cma_area_count_ptr) {
		pr_err("CMA Lister: Failed to find cma_areas or cma_area_count symbols.\n");
		return -EINVAL;
	}

	for (i = 0; i < *cma_area_count_ptr; i++) {
		struct cma *cma = &cma_areas_ptr[i];

		for (j = 0; j < cma->nranges; j++) {
			struct kd_region kd_region;

			kd_region.vbase_addr = 0;
			kd_region.pbase_addr =
				PFN_PHYS(cma->ranges[j].base_pfn);
			kd_region.size = PFN_PHYS(cma->ranges[j].count);
			kd_region.type = NODUMP_TYPE;
			ret = kdump_register_region(&kd_region, header);
			if (ret < 0) {
				pr_err("failed to add cma ram region in kdump\n");
				return ret;
			}
		}
	}
	return 0;
}
#else
static int kdump_register_cma_region(struct kd_header *header)
{
	struct cma *cma_areas_ptr = NULL;
	unsigned int *cma_area_count_ptr = NULL;
	int i = 0;
	int ret;

	cma_areas_ptr = (struct cma *)kallsym_lookup_name_func("cma_areas");
	cma_area_count_ptr =
		(unsigned int *)kallsym_lookup_name_func("cma_area_count");

	if (!cma_areas_ptr || !cma_area_count_ptr) {
		pr_err("CMA Lister: Failed to find cma_areas or cma_area_count symbols.\n");
		return -EINVAL;
	}

	for (i = 0; i < *cma_area_count_ptr; i++) {
		struct kd_region kd_region;

		kd_region.vbase_addr = 0;
		kd_region.pbase_addr = PFN_PHYS(cma_areas_ptr[i].base_pfn);
		kd_region.size = PFN_PHYS(cma_areas_ptr[i].count);
		kd_region.type = NODUMP_TYPE;
		ret = kdump_register_region(&kd_region, header);
		if (ret < 0) {
			pr_err("failed to add cma ram region in kdump\n");
			return ret;
		}
	}
	return 0;
}
#endif

static int kdump_register_sysram_region(struct kd_header *header)
{
	int ret;
	struct resource *ram_region;
	struct kd_region kd_region;

	for (ram_region = iomem_resource.child; ram_region;
	     ram_region = ram_region->sibling) {
		if (!ram_region->name ||
		    strcmp(ram_region->name, "System RAM") != 0) {
			continue;
		}
		kd_region.vbase_addr = 0;
		kd_region.pbase_addr = ram_region->start;
		kd_region.size = ram_region->end - ram_region->start + 1;
		kd_region.type = SYSRAM_TYPE;
		ret = kdump_register_region(&kd_region, header);
		if (ret < 0) {
			pr_err("failed to add sys ram region in kdump\n");
			return ret;
		}
	}
	return 0;
}

static int kdump_register_presentram_region(struct kd_header *header)
{
	int ret;
	struct memblock_region *region;
	struct kd_region kd_region;
	struct memblock *memblock =
		(struct memblock *)kallsym_lookup_name_func("memblock");

	for (region = memblock->memory.regions;
	     region < (memblock->memory.regions + memblock->memory.cnt);
	     region++) {
		kd_region.vbase_addr = 0;
		kd_region.pbase_addr = region->base;
		kd_region.size = region->size;
		kd_region.type = PRESENT_TYPE;
		ret = kdump_register_region(&kd_region, header);
		if (ret < 0) {
			pr_err("failed to add present ram region in kdump\n");
			return ret;
		}
	}
	return 0;
}

static int kdump_register_reservedram_region(struct kd_header *header)
{
	struct device_node *np;
	struct device_node *child;
	struct resource res;
	struct kd_region kd_region;
	int ret;

	np = of_find_node_by_path("/reserved-memory");
	if (!np)
		return -ENODEV;

	for_each_child_of_node(np, child) {
		if (!of_property_read_bool(child, "no-map"))
			continue;
		if (!of_device_is_available(child))
			continue;
		ret = of_address_to_resource(child, 0, &res);
		if (ret)
			continue;

		kd_region.vbase_addr = 0;
		kd_region.pbase_addr = res.start;
		kd_region.size = resource_size(&res);
		kd_region.type = RESERVED_TYPE;
		ret = kdump_register_region(&kd_region, header);
		if (ret < 0) {
			pr_err("failed to add reserved ram region in kdump\n");
			return ret;
		}
	}
	of_node_put(np);
	return 0;
}

static int kdump_register_kernel_info(void)
{
	int ret = 0;
	struct kd_header *local_header;

	if (!g_kd_header) {
		pr_err("kdump header is not mapped!\n");
		return -EIO;
	}
	local_header = kzalloc(sizeof(*local_header), GFP_KERNEL);
	if (!local_header)
		return -ENOMEM;
	kdump_init_header(local_header);

	ret = kdump_register_reservedram_region(local_header);
	if (ret < 0)
		goto OUT;
	ret = kdump_register_presentram_region(local_header);
	if (ret < 0)
		goto OUT;
	ret = kdump_register_sysram_region(local_header);
	if (ret < 0)
		goto OUT;
	ret = kdump_register_cma_region(local_header);
	if (ret < 0)
		goto OUT;
	ret = kdump_get_base_page_info(local_header);
	if (ret < 0)
		goto OUT;
	kdump_get_kernel_para(local_header);
	local_header->status = GET_REGION_INFO;
	local_header->crc = checksum32((u32 *)local_header,
				       sizeof(struct kd_header) - CRC_SIZE);
	memcpy_toio(g_kd_header, local_header, sizeof(*local_header));
OUT:
	kfree(local_header);
	return ret;
}

static int xr_kdump_probe(struct platform_device *pdev)
{
	int ret = 0;

	kallsym_lookup_name_func = get_kallsym_lookup_name_addr();
	if (kallsym_lookup_name_func == NULL) {
		pr_err("kallsym_lookup_name_func is NULL.\n");
		return -ENOENT;
	}

	if (DFX_MEM_KDUMP_ADDR == 0 ||
	    sizeof(struct kd_header) > DFX_MEM_KDUMP_SIZE) {
		pr_err("Invalid kdump reserved memory address or size %lu %d\n", sizeof(struct kd_header), DFX_MEM_KDUMP_SIZE);
		return -EINVAL;
	}
	g_kd_header = ioremap(DFX_MEM_KDUMP_ADDR, DFX_MEM_KDUMP_SIZE);
	if (!g_kd_header) {
		pr_err("ioremap for kdump reserved mem failed!\n");
		return -ENOMEM;
	}

	ret = kdump_register_kernel_info();
	if (ret < 0) {
		pr_err("kdump register kernel info failed.\n");
		goto err_iounmap;
	}

	ret = kdump_sysfs_create();
	if (ret) {
		pr_err("kdump sysfs create failed.\n");
		goto err_iounmap;
	}
	return 0;
err_iounmap:
	iounmap(g_kd_header);
	g_kd_header = NULL;
	return ret;
}

static void xr_kdump_remove(struct platform_device *pdev)
{
	kdump_sysfs_remove();
}

static const struct of_device_id xr_kdump_of_match[] = {
	{
		.compatible = "xring,kdump",
	},
	{},
};

static struct platform_driver xr_kdump_driver = {
	.probe = xr_kdump_probe,
	.remove = xr_kdump_remove,
	.driver = {
		.name = "xr_kdump",
		.of_match_table = xr_kdump_of_match,
	},
};

module_platform_driver(xr_kdump_driver);

MODULE_DESCRIPTION("XRing kdmup driver");
MODULE_LICENSE("GPL v2");
