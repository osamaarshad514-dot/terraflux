#include "tf_io_internal.h"

tf_slice tf_slice_sub(const tf_slice *s, size_t off, size_t len)
{
    tf_slice r = { NULL, 0 };
    if (!s || off > s->len)
        return r;
    if (off + len > s->len)
        len = s->len - off;
    r.data = s->data + off;
    r.len = len;
    return r;
}
