/*
 * g0335d: this platform's gralloc is the gralloc1-backed HAL (libgralloc1-adapter),
 * so the runtime private_handle_t layout is the one in libgralloc1/gr_priv_handle.h
 * (fd, fd_metadata, magic, flags, width, height, unaligned_w, unaligned_h, format,
 *  buffer_type, size, offset, ...).
 *
 * The legacy layout exported by libgralloc/gralloc_priv.h puts size/offset/bufferType
 * BEFORE format.  The decoder reads handle->size to mmap() the output buffer and to
 * validate it against drv_ctx.op_buf.buffer_size, so with the legacy layout it read
 * the aligned width instead (e.g. 1920) and mmap'd far too few bytes.
 *
 * libgralloc1/gralloc_priv.h is the complete gralloc1-generation header: it includes
 * gr_priv_handle.h (the matching layout) and still carries the usage/3D macros the
 * decoder uses (GRALLOC_USAGE_PRIVATE_MM_HEAP, GRALLOC_USAGE_PRIVATE_UNCACHED,
 * HAL_NO_3D, HAL_3D_*).  This header sits earlier in the include path than
 * $(TARGET_OUT_HEADERS)/qcom/display so <gralloc_priv.h> resolves to it.
 */
#ifndef G0335D_VDEC_GRALLOC_PRIV_COMPAT_H
#define G0335D_VDEC_GRALLOC_PRIV_COMPAT_H

#include <libgralloc1/gralloc_priv.h>

/* gr_priv_handle.h does not carry the QC-specific encodeable NV12 format */
#ifndef HAL_PIXEL_FORMAT_NV12_ENCODEABLE
#define HAL_PIXEL_FORMAT_NV12_ENCODEABLE 0x102
#endif

#endif /* G0335D_VDEC_GRALLOC_PRIV_COMPAT_H */
