#include "serialize/tf_serialize_internal.h"
#include "tf_session_internal.h"
#include "terraflux/tf_serialize.h"
#include "terraflux/tf_format.h"
#include "terraflux/tf_version.h"
#include "core/tf_endian.h"
#include "util/tf_crc32.h"

void tf_serialize_opts_init(tf_serialize_opts *opts)
{
    if (!opts) return;
    opts->include_payload = 1;
    opts->include_derived = 0;
    opts->compact_footer = 1;
    opts->target_version = TF_FORMAT_VERSION_CURRENT;
}

static tf_status write_header(tf_writer *w, uint32_t sec_count, uint64_t created)
{
    uint8_t hdr[TF_V2_HEADER_SIZE];
    uint32_t crc;
    memcpy(hdr, TF_MAGIC_V2, 4);
    tf_write_u16_le(hdr + 4, TF_FORMAT_VERSION_CURRENT);
    tf_write_u16_le(hdr + 6, 0);
    tf_write_u64_le(hdr + 8, created);
    tf_write_u64_le(hdr + 16, 0);
    tf_write_u32_le(hdr + 24, sec_count);
    crc = tf_crc32(hdr + 4, TF_V2_HEADER_SIZE - 8);
    tf_write_u32_le(hdr + 28, crc);
    return tf_writer_append(w, hdr, TF_V2_HEADER_SIZE);
}

tf_status tf_serialize_summary(tf_session *sess, const tf_serialize_opts *opts,
                               uint8_t **out_buf, size_t *out_len)
{
    tf_writer w;
    tf_status st;
    uint8_t sec_dir[64];
    size_t dir_len = 0;
    if (!sess || !sess->archive || !out_buf || !out_len) return TF_ERR_INVALID_ARG;
    (void)opts;
    st = tf_writer_init(&w, 8192);
    if (st != TF_OK) return st;
    st = write_header(&w, 2, sess->archive->parsed.header.created_utc);
    if (st != TF_OK) goto done;
    memset(sec_dir, 0, sizeof(sec_dir));
    dir_len = 64;
    st = tf_writer_append(&w, sec_dir, dir_len);
    if (st != TF_OK) goto done;
    *out_buf = w.buf;
    *out_len = w.len;
    w.buf = NULL;
done:
    tf_writer_free(&w);
    return st;
}
