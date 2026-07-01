#include "tf_format_internal.h"
#include "core/tf_internal.h"

const char *tf_strtab_get(const tf_strtab *st, uint32_t idx)
{
    if (!st || idx >= st->count)
        return "";
    return st->strings[idx] ? st->strings[idx] : "";
}

void tf_strtab_clear(tf_strtab *st)
{
    uint32_t i;
    if (!st) return;
    for (i = 0; i < st->count; i++)
        tf_free(st->strings[i]);
    tf_free(st->strings);
    tf_free(st->blob);
    memset(st, 0, sizeof(*st));
}

tf_status tf_strtab_load(tf_bufio *io, size_t sec_len, tf_strtab *out)
{
    uint32_t count, i;
    size_t start, table_bytes, string_base;
    uint32_t *offsets = NULL;
    tf_status st;

    if (!io || !out || sec_len < 8)
        return TF_ERR_INVALID_ARG;

    memset(out, 0, sizeof(*out));
    start = tf_bufio_tell(io);
    st = tf_bufio_read_u32(io, &count);
    if (st != TF_OK) return st;
    if (count > 65536) return TF_ERR_FORMAT;

    table_bytes = count * 4;
    string_base = 4 + table_bytes;
    if (string_base > sec_len) return TF_ERR_TRUNCATED;

    offsets = tf_malloc(count * sizeof(uint32_t));
    if (!offsets) return TF_ERR_NO_MEMORY;

    for (i = 0; i < count; i++) {
        st = tf_bufio_read_u32(io, &offsets[i]);
        if (st != TF_OK) goto fail;
        if (offsets[i] >= sec_len) {
            st = TF_ERR_REFERENCE;
            goto fail;
        }
    }

    out->blob_len = sec_len - string_base;
    out->blob = tf_malloc(out->blob_len + 1);
    if (!out->blob) { st = TF_ERR_NO_MEMORY; goto fail; }
    if (out->blob_len > 0) {
        st = tf_bufio_read(io, out->blob, out->blob_len);
        if (st != TF_OK) goto fail;
    }
    out->blob[out->blob_len] = 0;

    out->strings = tf_calloc(count + 1, sizeof(char *));
    if (!out->strings) { st = TF_ERR_NO_MEMORY; goto fail; }
    out->count = count;
    out->capacity = count;

    for (i = 0; i < count; i++) {
        uint32_t off = offsets[i];
        if (off >= string_base && off < sec_len) {
            size_t rel = off - string_base;
            if (rel < out->blob_len)
                out->strings[i] = tf_strdup((const char *)(out->blob + rel));
            else
                out->strings[i] = tf_strdup("");
        } else {
            out->strings[i] = tf_strdup("");
        }
    }

    tf_bufio_seek(io, start + sec_len);
    tf_free(offsets);
    return TF_OK;
fail:
    tf_free(offsets);
    tf_strtab_clear(out);
    return st;
}
