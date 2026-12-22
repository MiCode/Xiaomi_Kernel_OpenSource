/* SPDX-License-Identifier: GPL-2.0 */
/*
 * fs/f2fs/iextent.h
 *
 * Copyright (c) 2026 Xiaomi Technology Co., Ltd.
 *             http://www.mi.com/
 */
#ifndef __F2FS_INLINE_EXTENT_H_
#define __F2FS_INLINE_EXTENT_H_

#include <linux/types.h>

#define F2FS_IEXT_FORMAT_MAGIC1	0xF2F5EF00 /* F2FS Extent Format. */
/* Use invalid data blkaddr as inline-extent identifier. */
#define F2FS_IEXT_FORMAT_MAGIC2	(-3U)
struct f2fs_iext_header {
	__le32 magic1;		/* magic1 # to identify extent format. */
	/* magic2 # cannot be a valid blkaddr in non-inline-extent format.*/
	__le32 magic2;
	__le32 cnt;		/* total # of extents. */
	struct f2fs_extent exts[];
};

#define MAX_INLINE_EXTENTS(inode)	((ADDRS_PER_INODE(inode) * \
			sizeof(__le32) - sizeof(struct f2fs_iext_header)) / \
			sizeof(struct f2fs_extent))

#define EXT_FIRST_INDEX(__hdr__) ((__hdr__)->exts)
#define EXT_ENTRY_COUNT(__hdr__) (le32_to_cpu((__hdr__)->cnt))
#define EXT_LAST_INDEX(__hdr__) \
			(EXT_ENTRY_COUNT(__hdr__) ? \
			&(__hdr__)->exts[EXT_ENTRY_COUNT(__hdr__) - 1] : \
			NULL)

#define F2FS_EXT_LEN(ext) (le32_to_cpu((ext)->len))
#define F2FS_EXT_LOGICAL_START(ext) (le32_to_cpu((ext)->fofs))
#define F2FS_EXT_LOGICAL_END(ext) \
			((F2FS_EXT_LOGICAL_START(ext) + F2FS_EXT_LEN(ext)) - 1)
#define F2FS_EXT_PHYSICAL_START(ext) (le32_to_cpu((ext)->blk))
#define F2FS_EXT_PHYSICAL_END(ext) \
			((F2FS_EXT_PHYSICAL_START(ext) + F2FS_EXT_LEN(ext)) - 1)

#define IEXT_EXT_NUM 16
struct f2fs_iext_info {
	/* preallocated folio used for format conversion. */
	struct folio *convert_folio;
	struct mutex convert_lock;	/* protects convert_folio access */

	spinlock_t iext_ext_lock;
	unsigned char iext_ext_cnt;	/* extension count */
	unsigned char extensions[IEXT_EXT_NUM][F2FS_EXTENSION_LEN];
	bool iext_enable;
#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
	/* stat for inline extent code coverage. */
	atomic64_t left_merge_count;
	atomic64_t right_merge_count;
	atomic64_t fast_right_merge_count;
	atomic64_t lr_merge_count;
	atomic64_t split_left_count;
	atomic64_t split_right_count;
	atomic64_t split_mid_count;
	atomic64_t insert_new_ext_count;
	atomic64_t overwrite_ext_count;
	atomic64_t add_ext_count;
	atomic64_t del_ext_count;
	atomic64_t evict_last_ext_cnt;
	atomic64_t truncate_last_ext_cnt;
	atomic64_t drop_insert_new_ext_cnt;
	atomic64_t trigger_ext_format_convert;
#endif
};

enum {
	/* insert extent correctly */
	F2FS_IEXT_INSERT_NORMAL = 0,
	/* inline area cannot cover all direct blocks */
	F2FS_IEXT_INSERT_CONVERT,
	/* didn't modify inode folio, because no space and fofs is too big */
	F2FS_IEXT_INSERT_DROP,
	/* modify inode folio, but didn't insert due to no space */
	F2FS_IEXT_INSERT_REMOVED,
};

#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
#define INLINE_EXT_STAT_INC(iext_info, member) \
			atomic64_inc(&(iext_info)->member)
#else
#define INLINE_EXT_STAT_INC(iext_info, member) do { } while (0)
#endif

#ifdef CONFIG_F2FS_INLINE_EXTENT
static inline bool f2fs_iext_support_inline_extent(struct inode *inode,
			struct folio *ifolio)
{
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);

	if (__le32_to_cpu(eh->magic1) == F2FS_IEXT_FORMAT_MAGIC1 &&
			__le32_to_cpu(eh->magic2) == F2FS_IEXT_FORMAT_MAGIC2)
		return true;
	return false;
}

static inline void f2fs_iext_init_inline_extent(struct inode *inode,
			struct folio *ifolio)
{
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);

	eh->magic1 = __cpu_to_le32(F2FS_IEXT_FORMAT_MAGIC1);
	eh->magic2 = __cpu_to_le32(F2FS_IEXT_FORMAT_MAGIC2);
	eh->cnt = 0;
}

static inline bool f2fs_iext_is_enable(struct f2fs_sb_info *sbi)
{
	struct f2fs_iext_info *iext_info = sbi->iext_info;

	return READ_ONCE(iext_info->iext_enable);
}

static inline void f2fs_iext_set_enable(struct f2fs_sb_info *sbi, bool enable)
{
	struct f2fs_iext_info *iext_info = sbi->iext_info;

	WRITE_ONCE(iext_info->iext_enable, enable);
}

static inline block_t f2fs_iext_last_fofs(struct inode *inode,
			struct folio *ifolio)
{
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);

	if (EXT_ENTRY_COUNT(eh) == 0)
		return 0;

	return F2FS_EXT_LOGICAL_END(EXT_LAST_INDEX(eh));
}
#else
static inline bool f2fs_iext_support_inline_extent(struct inode *inode,
			struct folio *ifolio)
{
	return false;
}

static inline void f2fs_iext_init_inline_extent(struct inode *inode,
			struct folio *ifolio)
{
}

static inline bool f2fs_iext_is_enable(struct f2fs_sb_info *sbi)
{
	return false;
}

static inline void f2fs_iext_set_enable(struct f2fs_sb_info *sbi, bool enable)
{
}

static inline block_t f2fs_iext_last_fofs(struct inode *inode,
			struct folio *ifolio)
{
	return 0;
}
#endif

bool f2fs_iext_sanity_check(struct folio *ifolio);
int f2fs_iext_lookup_blkaddr(struct inode *inode, struct folio *ifolio,
					block_t fofs, block_t *blkaddr,
					unsigned int *len);
int f2fs_iext_update_data_blkaddr(struct inode *inode, struct folio *ifolio,
					block_t fofs, block_t blkaddr);
bool f2fs_iext_convert_to_inline_extent(struct inode *inode,
					struct folio *ifolio);
void f2fs_iext_convert_to_direct_blocks(struct inode *inode,
					struct folio *ifolio);
void f2fs_iext_truncate_from_blkaddr(struct inode *inode,
					struct folio *ifolio, block_t fofs);
int f2fs_iext_update_extension_list(struct f2fs_sb_info *sbi, const char *name,
					bool set);
int f2fs_iext_info_init(struct f2fs_sb_info *sbi);
void f2fs_iext_info_destroy(struct f2fs_sb_info *sbi);
#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
void f2fs_iext_show_stat(struct f2fs_sb_info *sbi, struct seq_file *s);
#endif
#endif
