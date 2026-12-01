/*
 * g0335d: this platform's gralloc is the gralloc1-backed HAL (libgralloc1-adapter),
 * so the runtime private_handle_t layout is the one in libgralloc1/gr_priv_handle.h
 * (fd, fd_metadata, magic, flags, width, height, unaligned_w, unaligned_h, format,
 *  buffer_type, size, offset, ...).
 *
 * The legacy layout exported by libgralloc/gralloc_priv.h (size/offset/bufferType
 * before format) does NOT match it: the encoder used to read width as size and got
 * format == 0, which made it reject every input buffer (OMX_ErrorHardware / -38).
 *
 * This header sits earlier in the include path than $(TARGET_OUT_HEADERS)/qcom/display
 * so that <gralloc_priv.h> resolves to the layout that actually matches the buffers.
 */
#ifndef G0335D_GRALLOC_PRIV_COMPAT_H
#define G0335D_GRALLOC_PRIV_COMPAT_H

#include <gr_priv_handle.h>

/* gr_priv_handle.h does not carry the QC-specific encodeable NV12 format */
#ifndef HAL_PIXEL_FORMAT_NV12_ENCODEABLE
#define HAL_PIXEL_FORMAT_NV12_ENCODEABLE 0x102
#endif

#endif /* G0335D_GRALLOC_PRIV_COMPAT_H */
