#include "serialize/tf_serialize_internal.h"
#include "tf_session_internal.h"
#include "terraflux/tf_recover.h"
#include "terraflux/tf_format.h"
#include "core/tf_endian.h"

static tf_status rebuild_footer(tf_writer *w, uint32_t xor_crc)
{
    uint8_t foot[8];
    tf_write_u32_le(foot, xor_crc);
    tf_write_u32_le(foot + 4, 0x464F4F54);
    return tf_writer_append(w, foot, 8);
}

tf_status tf_recover_rebuild_footer(tf_session *sess, uint8_t **out, size_t *out_len)
{
    tf_writer w;
    tf_archive *arch;
    uint32_t i, xor_crc = 0;
    tf_status st;
    if (!sess || !sess->archive) return TF_ERR_STATE;
    arch = sess->archive;
    st = tf_writer_init(&w, arch->data_len);
    if (st != TF_OK) return st;
    st = tf_writer_append(&w, arch->data, arch->data_len);
    if (st != TF_OK) goto done;
    for (i = 0; i < arch->parsed.section_count; i++) {
        if (arch->parsed.sections[i].kind != TF_SEC_FOOT)
            xor_crc ^= arch->parsed.sections[i].crc32;
    }
    st = rebuild_footer(&w, xor_crc);
    if (st != TF_OK) goto done;
    *out = w.buf;
    *out_len = w.len;
    w.buf = NULL;
done:
    tf_writer_free(&w);
    return st;
}
