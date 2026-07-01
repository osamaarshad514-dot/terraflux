#include "serialize/tf_serialize_internal.h"
#include "tf_session_internal.h"
#include "terraflux/tf_serialize.h"
#include "plugin/tf_plugin_internal.h"
#include "core/tf_endian.h"

tf_status tf_serialize_full(tf_session *sess, const tf_serialize_opts *opts,
                            uint8_t **out_buf, size_t *out_len)
{
    tf_writer w;
    tf_archive *arch;
    tf_status st;
    size_t i;
    if (!sess || !sess->archive || !out_buf || !out_len) return TF_ERR_INVALID_ARG;
    arch = sess->archive;
    st = tf_writer_init(&w, arch->data_len + 4096);
    if (st != TF_OK) return st;

    if (opts && !opts->include_payload) {
        st = tf_serialize_summary(sess, opts, out_buf, out_len);
        tf_writer_free(&w);
        return st;
    }

    st = tf_writer_append(&w, arch->data, arch->data_len);
    if (st != TF_OK) goto done;

    if (opts && opts->include_derived) {
        tf_window_table *wt = &arch->sections.windows;
        for (i = 0; i < wt->count; i++) {
            float scratch[4] = {0};
            (void)scratch;
        }
    }

    tf_plugin_emit(sess, TF_NOTIFY_SERIALIZE, &w.len);
    *out_buf = w.buf;
    *out_len = w.len;
    w.buf = NULL;
done:
    tf_writer_free(&w);
    return st;
}

void tf_serialize_free_buffer(uint8_t *buf)
{
    tf_free(buf);
}
