#ifndef TF_IO_INTERNAL_H
#define TF_IO_INTERNAL_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

typedef struct tf_bufio {
    const uint8_t *base;
    size_t         len;
    size_t         pos;
    int            owned;
} tf_bufio;

typedef struct tf_slice {
    const uint8_t *data;
    size_t         len;
} tf_slice;

tf_status tf_bufio_init(tf_bufio *io, const uint8_t *data, size_t len);
tf_status tf_bufio_read(tf_bufio *io, void *dst, size_t n);
tf_status tf_bufio_seek(tf_bufio *io, size_t pos);
tf_status tf_bufio_skip(tf_bufio *io, size_t n);
size_t    tf_bufio_remaining(const tf_bufio *io);
size_t    tf_bufio_tell(const tf_bufio *io);

tf_status tf_bufio_read_u8(tf_bufio *io, uint8_t *v);
tf_status tf_bufio_read_u16(tf_bufio *io, uint16_t *v);
tf_status tf_bufio_read_u32(tf_bufio *io, uint32_t *v);
tf_status tf_bufio_read_u64(tf_bufio *io, uint64_t *v);
tf_status tf_bufio_read_f32(tf_bufio *io, float *v);
tf_status tf_bufio_read_f64(tf_bufio *io, double *v);

tf_slice tf_slice_sub(const tf_slice *s, size_t off, size_t len);

#endif
