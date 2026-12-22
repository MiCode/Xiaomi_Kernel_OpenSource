// SPDX-License-Identifier: GPL-2.0 WITH Linux-syscall-note
#define CREATE_TRACE_POINTS
#include "codec-trace.h"

EXPORT_TRACEPOINT_SYMBOL_GPL(codec_event);

void codec_dbg_trace(void (*trace)(struct va_format *), const char *fmt,
	...)
{
	struct va_format vaf;
	va_list args;

	va_start(args, fmt);
	vaf.fmt = fmt;
	vaf.va = &args;
	trace(&vaf);
	va_end(args);
}
EXPORT_SYMBOL(codec_dbg_trace);
