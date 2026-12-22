// SPDX-License-Identifier: GPL-2.0
/*
 * fs/f2fs/iextent.c
 *
 * Copyright (c) 2026 Xiaomi Technology Co., Ltd.
 *             http://www.mi.com/
 */
#include <linux/f2fs_fs.h>
#include <linux/seq_file.h>

#include "f2fs.h"
#include "iextent.h"
#include <trace/events/f2fs.h>

/*
 * ASSERT - debug assertion for inline extent code.
 * Uses f2fs_bug_on when sbi is available, falls back to WARN_ON_ONCE otherwise.
 */
#define ASSERT(sbi, condition) do {			\
	if (!(sbi))					\
		WARN_ON_ONCE(!(condition));		\
	else						\
		f2fs_bug_on((sbi), !(condition));	\
} while (0)

bool f2fs_iext_sanity_check(struct folio *ifolio)
{
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(NULL, ifolio);
	struct f2fs_extent *ix;
	int inline_extents = EXT_ENTRY_COUNT(eh);
	int k;

	if (!S_ISREG(le16_to_cpu(F2FS_NODE(ifolio)->i.i_mode)))
		return false;

	if (inline_extents == 0)
		return true;

	ix = EXT_FIRST_INDEX(eh);
	for (k = 0; k < EXT_ENTRY_COUNT(eh); k++, ix++) {
		if (F2FS_EXT_LEN(ix) == 0)
			return false;
		if (F2FS_EXT_LOGICAL_START(ix) > UINT_MAX - F2FS_EXT_LEN(ix))
			return false;
		if (F2FS_EXT_PHYSICAL_START(ix) != NEW_ADDR &&
			F2FS_EXT_PHYSICAL_START(ix) >
			UINT_MAX - F2FS_EXT_LEN(ix))
			return false;
		if (k == 0)
			continue;
		if (F2FS_EXT_LOGICAL_START(ix) <=
				F2FS_EXT_LOGICAL_END(&ix[-1]))
			return false;
	}
	return true;
}

/*
 * Borrowed from ext4_ext_binsearch_idx.
 *
 * __iext_binsearch_idx:
 * binary search for the closest index of the given block
 * the header must be checked before calling this
 */
static int __iext_binsearch_idx(struct inode *inode, struct folio *ifolio,
			block_t block)
{
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);
	struct f2fs_extent *r, *l, *m;
	int index = 0;

	if (EXT_ENTRY_COUNT(eh) == 0)
		return -1;

	l = EXT_FIRST_INDEX(eh) + 1;
	r = EXT_LAST_INDEX(eh);
	while (l <= r) {
		m = l + (r - l) / 2;
		if (block < le32_to_cpu(m->fofs))
			r = m - 1;
		else
			l = m + 1;
	}

	index = l - EXT_FIRST_INDEX(eh) - 1;

#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
	{
		struct f2fs_sb_info *sbi = inode ? F2FS_I_SB(inode) : NULL;
		struct f2fs_extent *chix, *ix;
		int k;

		chix = ix = EXT_FIRST_INDEX(eh);
		for (k = 0; k < EXT_ENTRY_COUNT(eh); k++, ix++) {
			if (k != 0 && le32_to_cpu(ix->fofs) <=
			    le32_to_cpu(ix[-1].fofs)) {
				f2fs_debug(sbi, "k=%d, ix=0x%p, first=0x%p",
				       k, ix, EXT_FIRST_INDEX(eh));
				f2fs_debug(sbi, "%u <= %u",
				       le32_to_cpu(ix->fofs),
				       le32_to_cpu(ix[-1].fofs));
			}
			ASSERT(sbi, !(k && le32_to_cpu(ix->fofs)
					   <= le32_to_cpu(ix[-1].fofs)));
			if (block < le32_to_cpu(ix->fofs))
				break;
			chix = ix;
		}
		ASSERT(sbi, chix == l - 1);
	}
#endif

	return index;
}

static void __ext_add_one_entry(struct f2fs_iext_header *eh, int index,
			struct f2fs_extent *ext)
{
	int inline_extents = EXT_ENTRY_COUNT(eh);

	if (WARN_ON_ONCE(index < 0 || index > inline_extents))
		return;

	memmove(&eh->exts[index + 1], &eh->exts[index],
			(inline_extents - index) * sizeof(struct f2fs_extent));
	memcpy(&eh->exts[index], ext, sizeof(struct f2fs_extent));

	eh->cnt = cpu_to_le32(inline_extents + 1);
}

static void __ext_del_one_entry(struct f2fs_iext_header *eh, int index)
{
	int inline_extents = EXT_ENTRY_COUNT(eh);

	memmove(&eh->exts[index], &eh->exts[index + 1],
			(inline_extents - index - 1) *
			sizeof(struct f2fs_extent));

	eh->cnt = cpu_to_le32(inline_extents - 1);
}

enum {
	F2FS_EXT_HIT_LEFT = -1,
	F2FS_EXT_HIT_MID = 0,
	F2FS_EXT_HIT_RIGHT = 1,
};

static int __is_iextent_hit(struct f2fs_extent *ext, block_t fofs)
{
	block_t start = F2FS_EXT_LOGICAL_START(ext);
	block_t end = F2FS_EXT_LOGICAL_END(ext);

	if (fofs < start)
		return F2FS_EXT_HIT_LEFT;
	if (fofs > end)
		return F2FS_EXT_HIT_RIGHT;
	return F2FS_EXT_HIT_MID;
}

static bool __is_iextent_mergeable(struct f2fs_extent *left,
			struct f2fs_extent *right)
{
	block_t left_blk_start = F2FS_EXT_PHYSICAL_START(left);
	block_t right_blk_start = F2FS_EXT_PHYSICAL_START(right);

	if (F2FS_EXT_LOGICAL_END(left) + 1 != F2FS_EXT_LOGICAL_START(right))
		return false;

	/* NEW_ADDR always can merge. */
	if (left_blk_start == right_blk_start) {
		/*
		 * In fallocate context, FALLOC_FL_COLLAPSE_RANGE mode might
		 * cause `left_blk_start == right_blk_start` and not equal
		 * NEW_ADDR.
		 */
		if (left_blk_start == NEW_ADDR)
			return true;
		return false;
	}
	if (left_blk_start == NULL_ADDR ||
			left_blk_start == NEW_ADDR ||
			right_blk_start == NULL_ADDR ||
			right_blk_start == NEW_ADDR)
		return false;
	if (F2FS_EXT_PHYSICAL_END(left) + 1 != F2FS_EXT_PHYSICAL_START(right))
		return false;

	return true;
}

/*
 * 1. all single extent insert operation must check mergeable at first even for
 * split case.
 * 2. all -ENOSPC error will delete the old mapping except for case which will
 * split extent into 2 separate extent and insert new one.
 * 3. index point to 0th extent or extent which first fofs is bigger than @fofs.
 * 4. delete old mapping before insert new one even for extent which len is 1.
 */

static int __iext_insert_idx(struct inode *inode, struct folio *ifolio,
				block_t fofs, block_t blkaddr)
{
	struct f2fs_sb_info *sbi = F2FS_I_SB(inode);
	int max_inline_extents = MAX_INLINE_EXTENTS(inode);
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);
	int inline_extents = EXT_ENTRY_COUNT(eh);
	int index = 0, left = -1, right = -1, ret = 0, hit;
	int merge_bits = 0, max_split_cnt = 0;
	block_t fofs_start, fofs_end, blk_start;
	unsigned int len;
	struct f2fs_extent *last_ext;
	struct f2fs_extent split;
	struct f2fs_extent ext = {
		.fofs = cpu_to_le32(fofs),
		.blk = cpu_to_le32(blkaddr),
		.len = cpu_to_le32(1),
	};
#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
	struct f2fs_iext_info *iext_info = sbi->iext_info;
#endif

	ASSERT(sbi, EXT_ENTRY_COUNT(eh) <= MAX_INLINE_EXTENTS(inode));

	/* 1. insert empty inline extent area. */
	if (inline_extents == 0) {
		ASSERT(sbi, max_inline_extents > 0);
		INLINE_EXT_STAT_INC(iext_info, overwrite_ext_count);
		goto add_entry;
	}

	/* 2. try merge with last extent. */
	last_ext = EXT_LAST_INDEX(eh);
	if (__is_iextent_mergeable(last_ext, &ext)) {
		last_ext->len = cpu_to_le32(F2FS_EXT_LEN(last_ext) + 1);
		INLINE_EXT_STAT_INC(iext_info, fast_right_merge_count);
		goto out;
	}

	if (MAX_INLINE_EXTENTS(inode) == inline_extents &&
			fofs > F2FS_EXT_LOGICAL_END(last_ext)) {
		INLINE_EXT_STAT_INC(iext_info, drop_insert_new_ext_cnt);
		ret = -E2BIG;
		goto out;
	}
	/* 3. search extent. */
	index = __iext_binsearch_idx(inode, ifolio, fofs);

	fofs_start = F2FS_EXT_LOGICAL_START(&eh->exts[index]);
	fofs_end = F2FS_EXT_LOGICAL_END(&eh->exts[index]);
	blk_start = F2FS_EXT_PHYSICAL_START(&eh->exts[index]);
	len = F2FS_EXT_LEN(&eh->exts[index]);

	/* 4. check extent hit. */
	hit = __is_iextent_hit(&eh->exts[index], fofs);
	switch (hit) {
	case F2FS_EXT_HIT_LEFT:
		/* only if fofs < eh->exts[0].fofs. */
		ASSERT(sbi, index == 0);
		right = index;
		break;
	case F2FS_EXT_HIT_RIGHT:
		left = index;
		if (left + 1 < inline_extents)
			right = left + 1;
		break;
	case F2FS_EXT_HIT_MID:
		max_split_cnt = 0;

		/* 5. overwrite extent. */
		if (len == 1) {
			__ext_del_one_entry(eh, index);
			inline_extents = EXT_ENTRY_COUNT(eh);
			/*
			 * just overwrite for single extent, other cases may
			 * cause merge.
			 */
			if (inline_extents == 0) {
				/*
				 * blkaddr can be NULL_ADDR, so need to check
				 * before update.
				 */
				INLINE_EXT_STAT_INC(iext_info,
						overwrite_ext_count);
				goto add_entry;
			}
			if (index < inline_extents)
				right = index;
			if (index - 1 >= 0)
				index = left = index - 1;
			/*
			 * index may not change but extent content has already
			 * changed.
			 */
			fofs_start = F2FS_EXT_LOGICAL_START(&eh->exts[index]);
			fofs_end = F2FS_EXT_LOGICAL_END(&eh->exts[index]);
			blk_start = F2FS_EXT_PHYSICAL_START(&eh->exts[index]);
			len = F2FS_EXT_LEN(&eh->exts[index]);
			break;
		}
		/* 6. split extent. */
		if (blk_start == NEW_ADDR && blk_start == blkaddr)
			goto out;
		if (blk_start != NEW_ADDR &&
				blk_start + fofs - fofs_start == blkaddr)
			goto out;
		if (fofs_start == fofs || fofs_end == fofs)
			max_split_cnt = 1;
		else
			max_split_cnt = 2;
		switch (max_split_cnt) {
		case 1:
			/*
			 * Corner cases:
			 * 1. actual split count maybe 0 or 1, because @ext
			 * might merge with another extent.
			 * 2. truncate fofs at first even though ext can not
			 * merge and no space, because ext will add to inline
			 * extent area or may out of range of inline extent
			 * area.
			 */
			eh->exts[index].len = cpu_to_le32(F2FS_EXT_LEN(
						&eh->exts[index]) - 1);
			eh->exts[index].fofs = cpu_to_le32(fofs == fofs_start ?
						fofs_start + 1 : fofs_start);
			if (blk_start != NEW_ADDR)
				eh->exts[index].blk = cpu_to_le32(
						fofs == fofs_start ?
						blk_start + 1 : blk_start);
			/* add ext at index or 'index + 1' */
			if (fofs == fofs_end) {
				INLINE_EXT_STAT_INC(iext_info,
						split_right_count);
				/* may be can merge with the right of index */
				if (index + 1 < inline_extents)
					right = index + 1;
				else {
					index++; /* insert to next position. */
					goto add_entry;
				}
			} else {
				INLINE_EXT_STAT_INC(iext_info,
						split_left_count);
				/* may be can merge with the left of index */
				if (index - 1 >= 0)
					index = left = index - 1;
				else
					goto add_entry;
			}
			fofs_start = F2FS_EXT_LOGICAL_START(&eh->exts[index]);
			fofs_end = F2FS_EXT_LOGICAL_END(&eh->exts[index]);
			blk_start = F2FS_EXT_PHYSICAL_START(&eh->exts[index]);
			len = F2FS_EXT_LEN(&eh->exts[index]);
			break;
		case 2:
			if (inline_extents + max_split_cnt >
					max_inline_extents) {
				ret = -ENOSPC;
				goto out;
			}
			eh->exts[index].len = cpu_to_le32(fofs - fofs_start);

			split.fofs = cpu_to_le32(fofs + 1);
			split.len = cpu_to_le32(fofs_end - fofs);
			if (blk_start != NEW_ADDR)
				split.blk = cpu_to_le32(blk_start + fofs -
						fofs_start + 1);
			else
				split.blk = cpu_to_le32(blk_start);
			__ext_add_one_entry(eh, index + 1, &split);
			inline_extents = EXT_ENTRY_COUNT(eh);
			/* add ext between index and 'index + 1' */
			index++;
			INLINE_EXT_STAT_INC(iext_info, split_mid_count);
			goto add_entry;
		default:
			ASSERT(sbi, 0);
		}
		break;
	default:
		ASSERT(sbi, 0);
	}
	/* 7. try to merge extent. */
	if (left >= 0 && __is_iextent_mergeable(&eh->exts[left], &ext))
		merge_bits |= 1;
	if (right >= 0 && __is_iextent_mergeable(&ext, &eh->exts[right]))
		merge_bits |= (1 << 1);
	switch (merge_bits) {
	case 1:
		eh->exts[left].len = cpu_to_le32(F2FS_EXT_LEN(
					&eh->exts[left]) + 1);
		INLINE_EXT_STAT_INC(iext_info, right_merge_count);
		goto out;
	case 2:
		eh->exts[right].len = cpu_to_le32(F2FS_EXT_LEN(
					&eh->exts[right]) + 1);
		eh->exts[right].fofs = cpu_to_le32(fofs);
		eh->exts[right].blk = cpu_to_le32(blkaddr);
		INLINE_EXT_STAT_INC(iext_info, left_merge_count);
		goto out;
	case 3:
		eh->exts[left].len = cpu_to_le32(F2FS_EXT_LEN(&eh->exts[left])
					+ 1 + F2FS_EXT_LEN(&eh->exts[right]));
		__ext_del_one_entry(eh, right);
		INLINE_EXT_STAT_INC(iext_info, del_ext_count);
		INLINE_EXT_STAT_INC(iext_info, lr_merge_count);
		goto out;
	default:
		/* no extent can merge. */
		ASSERT(sbi, merge_bits == 0);
	}
	/* insert ext after found index. always false for split case. */
	if (fofs > fofs_start)
		index++;
	INLINE_EXT_STAT_INC(iext_info, insert_new_ext_count);
add_entry:
	/*
	 * Just bypass insert new NULL_ADDR, because the old blkaddr can not
	 * be NULL_ADDR, and inserting need to delete it at first.
	 * This will bypass all newly NULL_ADDR insert operation.
	 */
	if (blkaddr == NULL_ADDR) {
		/* ret = 0; delete succeed. */
		goto out;
	}
	if (inline_extents + 1 > max_inline_extents) {
		ret = -ENOSPC;
		goto out;
	}
	/* 8. insert as new extent. */
	INLINE_EXT_STAT_INC(iext_info, add_ext_count);
	__ext_add_one_entry(eh, index, &ext);
out:
	ASSERT(sbi, EXT_ENTRY_COUNT(eh) <= MAX_INLINE_EXTENTS(inode));
	return ret;
}

/* Lookup whether fofs is exists in inline extent area. */
static int __iext_lookup_data_blkaddr(struct inode *inode, struct folio *ifolio,
				block_t fofs, block_t *blkaddr,
				unsigned int *len)
{
	int index, hit;
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);
	int inline_extents = EXT_ENTRY_COUNT(eh);
	block_t blk_start, fofs_start;

	if (inline_extents == 0)
		return -ENOENT;
	index = __iext_binsearch_idx(inode, ifolio, fofs);
	hit = __is_iextent_hit(&eh->exts[index], fofs);
	if (hit != F2FS_EXT_HIT_MID)
		return -ENOENT;
	blk_start = F2FS_EXT_PHYSICAL_START(&eh->exts[index]);
	fofs_start = F2FS_EXT_LOGICAL_START(&eh->exts[index]);
	if (blk_start == NEW_ADDR) {
		*blkaddr = blk_start;
		if (len)
			*len = 1;
	} else {
		*blkaddr = blk_start + fofs - fofs_start;
		if (len)
			*len = F2FS_EXT_LEN(&eh->exts[index]) -
					(fofs - fofs_start);
	}
	return 0;
}

int f2fs_iext_lookup_blkaddr(struct inode *inode, struct folio *ifolio,
					block_t fofs, block_t *blkaddr,
					unsigned int *len)
{
	int error = 0;
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);
	struct f2fs_extent *last_ext = EXT_LAST_INDEX(eh);

	if (inode)
		trace_f2fs_iext_lookup_blkaddr_start(inode, fofs);

	if (EXT_ENTRY_COUNT(eh) == 0 || F2FS_EXT_LOGICAL_END(last_ext) < fofs)
		error = -ENOENT;
	else
		error = __iext_lookup_data_blkaddr(inode, ifolio, fofs,
						blkaddr, len);

	/* return NULL_ADDR for direct blocks. */
	if (error && (!inode || fofs < ADDRS_PER_INODE(inode))) {
		*blkaddr = NULL_ADDR;
		error = 0;
		if (len)
			*len = 1;
	}

	if (inode && !error)
		trace_f2fs_iext_lookup_blkaddr_end(inode, fofs,
						*blkaddr, len ? *len : 1);

	return error;
}

/*
 * Exceptions:
 * 1. inline extent area is full, blkaddr is overlap with EXT_LAST_INDEX()
 *    1.1 blkaddr hit the right/left most or middle blk of EXT_LAST_INDEX()
 *    1.2 the above cases is similar with extent merge
 * 2. inline extent area is full, blkaddr is less than EXT_LAST_INDEX()
 *    2.1 remove EXT_LAST_INDEX() and try again.
 * 3. inline extent area is full, blkaddr is bigger than EXT_LAST_INDEX(), just
 *    drop it.
 *
 * The above exceptions will be handled twice at most, because 1 insert
 * operation may cause 2 extent insert operations at most.
 *
 * This function inform whether need to mark inode folio as dirty through return
 * value.
 */

int f2fs_iext_update_data_blkaddr(struct inode *inode, struct folio *ifolio,
					block_t fofs, block_t blkaddr)
{
	struct f2fs_sb_info *sbi = F2FS_I_SB(inode);
	int error = 0, retry_cnt = 2, hit;
	int direct_blocks = ADDRS_PER_INODE(inode);
	unsigned int len;
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);
	struct f2fs_extent *last_ext;
	block_t fofs_start;
#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
	struct f2fs_iext_info *iext_info = sbi->iext_info;
#endif

	trace_f2fs_iext_update_data_blkaddr(inode, fofs, blkaddr);

retry:
	ASSERT(sbi, retry_cnt >= 0);
	ASSERT(sbi, EXT_ENTRY_COUNT(eh) <= MAX_INLINE_EXTENTS(inode));
	error = __iext_insert_idx(inode, ifolio, fofs, blkaddr);

	if (!error)
		return 0;
	/*
	 * fofs doesn't exists in inline extent area and bigger than last
	 * fofs. Caller only need to give up insert.
	 */
	if (error == -E2BIG && fofs >= direct_blocks)
		return F2FS_IEXT_INSERT_DROP;
	/* evict the last extent and try to insert again. */
	/* must be after __iext_insert_idx, which might remove extent. */
	last_ext = EXT_LAST_INDEX(eh);
	ASSERT(sbi, last_ext);
	if (!last_ext)
		return F2FS_IEXT_INSERT_CONVERT;
	fofs_start = F2FS_EXT_LOGICAL_START(last_ext);
	len = F2FS_EXT_LEN(last_ext);
	hit = __is_iextent_hit(last_ext, fofs);
	switch (hit) {
	case F2FS_EXT_HIT_LEFT:
		/*
		 * if last extent cover direct blocks, we must interrupt and
		 * trigger format conversion.
		 */
		if (fofs_start < direct_blocks) {
			error = F2FS_IEXT_INSERT_CONVERT;
			INLINE_EXT_STAT_INC(iext_info,
					trigger_ext_format_convert);
			goto out;
		}
		/*
		 * whether fofs exceed ADDRS_PER_INODE or not, just delete the
		 * lastest extent and try again.
		 */
		INLINE_EXT_STAT_INC(iext_info, evict_last_ext_cnt);
		__ext_del_one_entry(eh, EXT_ENTRY_COUNT(eh) - 1);
		break;
	case F2FS_EXT_HIT_RIGHT:
		/*
		 * don't need to cache it in inline extent area and old mapping
		 * has already removed.
		 */
		if (fofs >= direct_blocks) {
			INLINE_EXT_STAT_INC(iext_info, drop_insert_new_ext_cnt);
			error = F2FS_IEXT_INSERT_REMOVED;
			goto out;
		}
		INLINE_EXT_STAT_INC(iext_info, trigger_ext_format_convert);
		error = F2FS_IEXT_INSERT_CONVERT;
		goto out;
	case F2FS_EXT_HIT_MID:
		/*
		 * if `len == 1` then {fofs, blkaddr, 1} already overwrite old
		 * extent.
		 */
		ASSERT(sbi, len > 1);
		/*
		 * truncate [fofs + 1, fofs_start + len - 1] and replace
		 * last_ext with {fofs, blkaddr, 1}.
		 * `fofs == fofs_start` will never happen, because
		 * __iext_insert_idx will truncate fofs.
		 *
		 * truncate [fofs, fofs_start + len - 1] when fofs are out of
		 * range of [0, direct_blocks).
		 */
		if (fofs > fofs_start && fofs >= direct_blocks) {
			last_ext->len = cpu_to_le32(fofs - fofs_start);
			INLINE_EXT_STAT_INC(iext_info, truncate_last_ext_cnt);
			if (EXT_ENTRY_COUNT(eh) == MAX_INLINE_EXTENTS(inode)) {
				error = F2FS_IEXT_INSERT_REMOVED;
				goto out;
			}
		} else {
			error = F2FS_IEXT_INSERT_CONVERT;
			goto out;
		}
		break;
	}
	ASSERT(sbi, EXT_ENTRY_COUNT(eh) <= MAX_INLINE_EXTENTS(inode));
	retry_cnt--;
	goto retry;
out:
	return error;
}

static int __iext_convert_to_inline_extent(struct inode *inode,
				       struct folio *direct_folio,
				       struct folio *extent_folio)
{
	int i = 0, error, direct_blocks = ADDRS_PER_INODE(inode);
	__le32 *arr = (__le32 *)get_dnode_addr(inode, direct_folio);

	for (; i < direct_blocks; i++) {
		error = __iext_insert_idx(inode, extent_folio, i,
					le32_to_cpu(arr[i]));
		if (error)
			return error;
	}

	return 0;
}

bool f2fs_iext_convert_to_inline_extent(struct inode *inode,
					struct folio *ifolio)
{
	struct f2fs_iext_info *iext_info = F2FS_I_SB(inode)->iext_info;
	bool updated = false;
	int ret;

	if (f2fs_iext_support_inline_extent(inode, ifolio))
		goto out;

	mutex_lock(&iext_info->convert_lock);
	memcpy(folio_address(iext_info->convert_folio),
				folio_address(ifolio), PAGE_SIZE);
	f2fs_iext_init_inline_extent(inode, ifolio);
	ret = __iext_convert_to_inline_extent(inode, iext_info->convert_folio,
				ifolio);
	if (ret)
		memcpy(folio_address(ifolio),
				folio_address(iext_info->convert_folio),
				PAGE_SIZE);
	else
		updated = true;
	mutex_unlock(&iext_info->convert_lock);

out:
	return updated;
}

static void __iext_convert_to_direct_blocks(struct inode *inode,
					struct folio *direct_folio,
					struct folio *extent_folio)
{
	int i = 0, direct_blocks = ADDRS_PER_INODE(inode);
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, extent_folio);
	int inline_extents = EXT_ENTRY_COUNT(eh);
	int j, len;
	struct f2fs_extent *ext;
	block_t fofs_start = 0, blk_start;
	__le32 *arr = (__le32 *)get_dnode_addr(inode, direct_folio);

	/* set default to NULL_ADDR. */
	memset(arr, 0, sizeof(__le32) * direct_blocks);
	for (; fofs_start < direct_blocks && i < inline_extents; i++) {
		ext = &eh->exts[i];
		len = F2FS_EXT_LEN(ext);
		fofs_start = F2FS_EXT_LOGICAL_START(ext);
		blk_start = F2FS_EXT_PHYSICAL_START(ext);
		for (j = 0; j < len && fofs_start < direct_blocks; j++) {
			if (blk_start == NEW_ADDR)
				arr[fofs_start++] = cpu_to_le32(blk_start);
			else
				arr[fofs_start++] = cpu_to_le32(blk_start + j);
		}
	}
}

void f2fs_iext_convert_to_direct_blocks(struct inode *inode,
					struct folio *ifolio)
{
	struct f2fs_iext_info *iext_info = F2FS_I_SB(inode)->iext_info;

	mutex_lock(&iext_info->convert_lock);
	memcpy_to_folio(iext_info->convert_folio, 0,
			folio_address(ifolio), PAGE_SIZE);
	__iext_convert_to_direct_blocks(inode, ifolio,
			iext_info->convert_folio);
	mutex_unlock(&iext_info->convert_lock);
}

/* truncate extent starting from @fofs. */
void f2fs_iext_truncate_from_blkaddr(struct inode *inode,
					struct folio *ifolio, block_t fofs)
{
	struct f2fs_sb_info *sbi = F2FS_I_SB(inode);
	int index, hit;
	unsigned int len;
	struct f2fs_iext_header *eh =
		(struct f2fs_iext_header *)get_dnode_addr(inode, ifolio);
	int inline_extents = EXT_ENTRY_COUNT(eh);
	struct f2fs_extent *ext;
	block_t fofs_start;

	if (inline_extents == 0)
		return;
	index = __iext_binsearch_idx(inode, ifolio, fofs);

	ext = &eh->exts[index];

	hit = __is_iextent_hit(ext, fofs);
	switch (hit) {
	case F2FS_EXT_HIT_LEFT:
		ASSERT(sbi, index == 0);
		eh->cnt = cpu_to_le32(0);
		break;
	case F2FS_EXT_HIT_RIGHT:
		eh->cnt = cpu_to_le32(index + 1);
		break;
	case F2FS_EXT_HIT_MID:
		fofs_start = F2FS_EXT_LOGICAL_START(ext);
		len = F2FS_EXT_LEN(ext);

		if (len == 1 || fofs == fofs_start) {
			eh->cnt = cpu_to_le32(index);
			break;
		}
		ext->len = cpu_to_le32(fofs - fofs_start);
		eh->cnt = cpu_to_le32(index + 1);
		break;
	default:
		ASSERT(sbi, 0);
	}
}

int f2fs_iext_info_init(struct f2fs_sb_info *sbi)
{
	struct f2fs_iext_info *iext_info;
	struct page *page;

	iext_info = f2fs_kvzalloc(sbi, sizeof(struct f2fs_iext_info),
				GFP_KERNEL);
	if (!iext_info)
		return -ENOMEM;

	page = alloc_pages(GFP_KERNEL, 0);
	if (!page) {
		kvfree(iext_info);
		return -ENOMEM;
	}

	iext_info->convert_folio = page_folio(page);
	mutex_init(&iext_info->convert_lock);
	spin_lock_init(&iext_info->iext_ext_lock);
	sbi->iext_info = iext_info;
	return 0;
}

void f2fs_iext_info_destroy(struct f2fs_sb_info *sbi)
{
	if (sbi->iext_info == NULL)
		return;
	__free_page(folio_page(sbi->iext_info->convert_folio, 0));
	kvfree(sbi->iext_info);
}

int f2fs_iext_update_extension_list(struct f2fs_sb_info *sbi, const char *name,
					bool set)
{
	struct f2fs_iext_info *iext_info = sbi->iext_info;
	__u8 (*extlist)[F2FS_EXTENSION_LEN] = iext_info->extensions;
	int count;
	int i, ret = 0;
	unsigned long flag;

	if (strlen(name) >= F2FS_EXTENSION_LEN)
		return -EINVAL;

	spin_lock_irqsave(&iext_info->iext_ext_lock, flag);
	count = iext_info->iext_ext_cnt;
	if (set && count == IEXT_EXT_NUM) {
		ret = -EINVAL;
		goto out;
	}
	for (i = 0; i < count; i++) {
		if (strcmp(name, extlist[i]))
			continue;

		if (set) {
			ret = -EINVAL;
			goto out;
		}

		memcpy(extlist[i], extlist[i + 1],
				F2FS_EXTENSION_LEN * (count - i - 1));
		memset(extlist[count - 1], 0, F2FS_EXTENSION_LEN);
		iext_info->iext_ext_cnt--;
		goto out;
	}

	if (!set) {
		ret = -EINVAL;
		goto out;
	}

	memcpy(extlist[count], name, strlen(name));
	iext_info->iext_ext_cnt++;
out:
	spin_unlock_irqrestore(&iext_info->iext_ext_lock, flag);
	return ret;
}

#ifdef CONFIG_F2FS_INLINE_EXTENT_DEBUG
void f2fs_iext_show_stat(struct f2fs_sb_info *sbi, struct seq_file *s)
{
	struct f2fs_iext_info *iext_info = sbi->iext_info;

	seq_printf(s, "Inline extent code coverage statistics:\n"
		"  - left_merge_count: %llu\n"
		"  - right_merge_count: %llu\n"
		"  - fast_right_merge_count: %llu\n"
		"  - lr_merge_count: %llu\n"
		"  - split_left_count: %llu\n"
		"  - split_right_count: %llu\n"
		"  - split_mid_count: %llu\n"
		"  - insert_new_ext_count: %llu\n"
		"  - overwrite_ext_count: %llu\n"
		"  - add_ext_count: %llu\n"
		"  - del_ext_count: %llu\n"
		"  - evict_last_ext_cnt: %llu\n"
		"  - truncate_last_ext_cnt: %llu\n"
		"  - drop_insert_new_ext_cnt: %llu\n"
		"  - trigger_ext_format_convert: %llu\n",
		atomic64_read(&iext_info->left_merge_count),
		atomic64_read(&iext_info->right_merge_count),
		atomic64_read(&iext_info->fast_right_merge_count),
		atomic64_read(&iext_info->lr_merge_count),
		atomic64_read(&iext_info->split_left_count),
		atomic64_read(&iext_info->split_right_count),
		atomic64_read(&iext_info->split_mid_count),
		atomic64_read(&iext_info->insert_new_ext_count),
		atomic64_read(&iext_info->overwrite_ext_count),
		atomic64_read(&iext_info->add_ext_count),
		atomic64_read(&iext_info->del_ext_count),
		atomic64_read(&iext_info->evict_last_ext_cnt),
		atomic64_read(&iext_info->truncate_last_ext_cnt),
		atomic64_read(&iext_info->drop_insert_new_ext_cnt),
		atomic64_read(&iext_info->trigger_ext_format_convert));
}
#endif
