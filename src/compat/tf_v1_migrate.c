#include "serialize/tf_serialize_internal.h"
#include "tf_session_internal.h"
#include "terraflux/tf_compat.h"
#include "terraflux/tf_format.h"
#include "terraflux/tf_version.h"
#include "core/tf_endian.h"

tf_status tf_compat_migrate_v1(tf_session *sess, uint8_t **out_buf, size_t *out_len)
{
    tf_writer w;
    tf_archive *arch;
    uint8_t hdr[TF_V2_HEADER_SIZE];
    tf_status st;
    if (!sess || !sess->archive || !out_buf || !out_len) return TF_ERR_INVALID_ARG;
    arch = sess->archive;
    if (!arch->parsed.is_legacy_v1) return TF_ERR_UNSUPPORTED;
    st = tf_writer_init(&w, arch->data_len + 256);
    if (st != TF_OK) return st;
    memcpy(hdr, TF_MAGIC_V2, 4);
    tf_write_u16_le(hdr + 4, TF_FORMAT_VERSION_CURRENT);
    tf_write_u16_le(hdr + 6, 0x0001);
    tf_write_u64_le(hdr + 8, arch->parsed.header.created_utc);
    tf_write_u64_le(hdr + 16, 0);
    tf_write_u32_le(hdr + 24, arch->parsed.section_count);
    st = tf_writer_append(&w, hdr, TF_V2_HEADER_SIZE);
    if (st != TF_OK) goto done;
    if (arch->data_len > TF_V1_HEADER_SIZE) {
        st = tf_writer_append(&w, arch->data + TF_V1_HEADER_SIZE,
                              arch->data_len - TF_V1_HEADER_SIZE);
    }
    *out_buf = w.buf;
    *out_len = w.len;
    w.buf = NULL;
done:
    tf_writer_free(&w);
    return st;
}

void tf_compat_free_buffer(uint8_t *buf)
{
    tf_free(buf);
}
