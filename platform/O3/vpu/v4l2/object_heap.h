/*
*
*    Copyright (c) 2017 - 2021 VeriSilicon Inc. All Rights Reserved.
*
*
*
*
 */

#ifndef _OBJECT_HEAP_H_
#define _OBJECT_HEAP_H_

#include "hantro_mutext.h"

#define OBJECT_HEAP_OFFSET_MASK 0x7F000000
#define OBJECT_HEAP_ID_MASK 0x00FFFFFF

#define CONFIG_ID_OFFSET 0x01000000
#define CONTEXT_ID_OFFSET 0x02000000
#define SURFACE_ID_OFFSET 0x04000000
#define BUFFER_ID_OFFSET 0x08000000
#define IMAGE_ID_OFFSET 0x0a000000
#define SUBPIC_ID_OFFSET 0x10000000

#define ENC_HEVC_H264_ID_OFFSET 0x20000000
#define ENC_HEVC_H264_PRIV_RECON_BUFF_ID_OFFSET 0x20100000

#define ENC_JPEG_ID_OFFSET 0x21000000

#define DEC_HEVC_H264_ID_OFFSET 0x30000000
#define DEC_JPEG_ID_OFFSET 0x31000000
#define DEC_VP9_ID_OFFSET 0x32000000
#define DEC_MPEG2_ID_OFFSET 0x33000000

typedef struct vsi_object_base *vsi_object_base_p;
typedef struct vsi_object_heap *vsi_object_heap_p;

struct vsi_object_base {
  int id;
  int next_free;
};

struct vsi_object_heap {
  int object_size;
  int id_offset;
  int next_free;
  int heap_size;
  int heap_increment;
  _HANTROMutex mutex;
  void **bucket;
  int num_buckets;
};

typedef int vsi_object_heap_iterator;

int vsi_object_heap_init(vsi_object_heap_p heap, int vsi_object_size, int id_offset);

int vsi_object_heap_allocate(vsi_object_heap_p heap);

vsi_object_base_p vsi_object_heap_lookup(vsi_object_heap_p heap, int id);

vsi_object_base_p vsi_object_heap_first(vsi_object_heap_p heap, vsi_object_heap_iterator *iter);

vsi_object_base_p vsi_object_heap_next(vsi_object_heap_p heap, vsi_object_heap_iterator *iter);

void vsi_object_heap_free(vsi_object_heap_p heap, vsi_object_base_p obj);

void vsi_object_heap_destroy(vsi_object_heap_p heap);

#define object_base_p vsi_object_base_p
#define object_heap_p vsi_object_heap_p
#define object_base vsi_object_base
#define object_heap vsi_object_heap
#define object_heap_iterator vsi_object_heap_iterator
#define object_heap_init vsi_object_heap_init
#define object_heap_allocate vsi_object_heap_allocate
#define object_heap_lookup vsi_object_heap_lookup
#define object_heap_first vsi_object_heap_first
#define object_heap_next vsi_object_heap_next
#define object_heap_free vsi_object_heap_free
#define object_heap_destroy vsi_object_heap_destroy

#endif
