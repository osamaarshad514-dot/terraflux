#include "tf_io_internal.h"
#include "core/tf_internal.h"

tf_status tf_bufio_init(tf_bufio *io, const uint8_t *data, size_t len)
{
    if (!io || !data)
        return TF_ERR_INVALID_ARG;
    io->base = data;
    io->len = len;
    io->pos = 0;
    io->owned = 0;
    return TF_OK;
}

tf_status tf_bufio_read(tf_bufio *io, void *dst, size_t n)
{
    if (!io || !dst)
        return TF_ERR_INVALID_ARG;
    if (io->pos + n > io->len)
        return TF_ERR_TRUNCATED;
    memcpy(dst, io->base + io->pos, n);
    io->pos += n;
    return TF_OK;
}

tf_status tf_bufio_seek(tf_bufio *io, size_t pos)
{
    if (!io)
        return TF_ERR_INVALID_ARG;
    if (pos > io->len)
        return TF_ERR_IO;
    io->pos = pos;
    return TF_OK;
}

tf_status tf_bufio_skip(tf_bufio *io, size_t n)
{
    if (!io)
        return TF_ERR_INVALID_ARG;
    if (io->pos + n > io->len)
        return TF_ERR_TRUNCATED;
    io->pos += n;
    return TF_OK;
}

size_t tf_bufio_remaining(const tf_bufio *io)
{
    if (!io || io->pos >= io->len)
        return 0;
    return io->len - io->pos;
}

size_t tf_bufio_tell(const tf_bufio *io)
{
    return io ? io->pos : 0;
}

tf_status tf_bufio_read_u8(tf_bufio *io, uint8_t *v)
{
    return tf_bufio_read(io, v, 1);
}

tf_status tf_bufio_read_u16(tf_bufio *io, uint16_t *v)
{
    uint8_t b[2];
    tf_status st = tf_bufio_read(io, b, 2);
    if (st != TF_OK)
        return st;
    *v = (uint16_t)b[0] | ((uint16_t)b[1] << 8);
    return TF_OK;
}

tf_status tf_bufio_read_u32(tf_bufio *io, uint32_t *v)
{
    uint8_t b[4];
    tf_status st = tf_bufio_read(io, b, 4);
    if (st != TF_OK)
        return st;
    *v = (uint32_t)b[0] | ((uint32_t)b[1] << 8) |
         ((uint32_t)b[2] << 16) | ((uint32_t)b[3] << 24);
    return TF_OK;
}

tf_status tf_bufio_read_u64(tf_bufio *io, uint64_t *v)
{
    uint32_t lo, hi;
    tf_status st = tf_bufio_read_u32(io, &lo);
    if (st != TF_OK)
        return st;
    st = tf_bufio_read_u32(io, &hi);
    if (st != TF_OK)
        return st;
    *v = (uint64_t)lo | ((uint64_t)hi << 32);
    return TF_OK;
}

tf_status tf_bufio_read_f32(tf_bufio *io, float *v)
{
    return tf_bufio_read(io, v, sizeof(*v));
}

tf_status tf_bufio_read_f64(tf_bufio *io, double *v)
{
    return tf_bufio_read(io, v, sizeof(*v));
}
