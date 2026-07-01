#include "tf_session_internal.h"
#include "tf_format_internal.h"
#include "tf_cache_internal.h"
#include "tf_index_internal.h"
#include "core/tf_diag.h"
#include "plugin/tf_plugin_internal.h"
#include "terraflux/tf_session.h"
#include "terraflux/tf_cache.h"

static void archive_destroy(tf_archive *arch)
{
    if (!arch) return;
    if (!arch->data_borrowed)
        tf_free(arch->owned_data);
    tf_loaded_sections_clear(&arch->sections);
    if (arch->index_ptr) {
        tf_index *idx = arch->index_ptr;
        tf_free(idx->entries);
        tf_free(idx);
    }
    tf_free(arch);
}

tf_status tf_session_create(const tf_config *cfg, tf_session **out)
{
    tf_session *s;
    if (!out) return TF_ERR_INVALID_ARG;
    s = tf_calloc(1, sizeof(*s));
    if (!s) return TF_ERR_NO_MEMORY;
    if (cfg) s->cfg = *cfg;
    else tf_config_init(&s->cfg);
    s->scratch_len = s->cfg.scratch_bytes;
    if (s->scratch_len) {
        s->scratch = tf_malloc(s->scratch_len);
        if (!s->scratch) { tf_free(s); return TF_ERR_NO_MEMORY; }
    }
    s->window_cache = tf_window_cache_create(s->cfg.cache_capacity);
    s->derived_cache = tf_derived_cache_create(s->cfg.cache_capacity / 2 + 1);
  if (!s->window_cache || !s->derived_cache) {
        tf_session_destroy(s);
        return TF_ERR_NO_MEMORY;
    }
    *out = s;
    return TF_OK;
}

void tf_session_destroy(tf_session *sess)
{
    if (!sess) return;
    tf_session_close(sess);
    tf_window_cache_destroy(sess->window_cache);
    tf_derived_cache_destroy(sess->derived_cache);
    tf_free(sess->scratch);
    tf_free(sess);
}

static tf_status open_internal(tf_session *sess, const uint8_t *data, size_t len, int borrow)
{
    tf_status st;
    tf_archive *arch;
    if (!sess || !data) return TF_ERR_INVALID_ARG;
    if (sess->archive) tf_session_close(sess);

    arch = tf_calloc(1, sizeof(*arch));
    if (!arch) return TF_ERR_NO_MEMORY;

    st = tf_parser_load_archive(data, len, sess->cfg.allow_legacy_v1, arch);
    if (st != TF_OK) { tf_free(arch); return st; }

    arch->data_borrowed = borrow;
    if (borrow) {
        arch->data = data;
        arch->data_len = len;
    } else {
        arch->owned_data = tf_malloc(len);
        if (!arch->owned_data) { archive_destroy(arch); return TF_ERR_NO_MEMORY; }
        memcpy(arch->owned_data, data, len);
        arch->data = arch->owned_data;
        arch->data_len = len;
    }

    sess->archive = arch;
    sess->generation++;
    tf_plugin_emit(sess, TF_NOTIFY_OPEN, arch);

    if (sess->cfg.build_index_on_open) {
        tf_index *idx = NULL;
        if (tf_index_builder_run(arch, &idx) == TF_OK) {
            arch->index_ptr = idx;
            arch->index_built = 1;
            tf_plugin_emit(sess, TF_NOTIFY_INDEX_BUILT, idx);
        }
    }
    return TF_OK;
}

tf_status tf_session_open_memory(tf_session *sess, const uint8_t *data, size_t len)
{
    return open_internal(sess, data, len, 1);
}

tf_status tf_session_open_buffer(tf_session *sess, uint8_t *data, size_t len, int borrow)
{
    return open_internal(sess, data, len, borrow);
}

void tf_session_close(tf_session *sess)
{
    if (!sess || !sess->archive) return;
    tf_plugin_emit(sess, TF_NOTIFY_CLOSE, sess->archive);
    tf_cache_evict_all(sess);
    archive_destroy(sess->archive);
    sess->archive = NULL;
}

tf_status tf_session_reset(tf_session *sess)
{
    const uint8_t *data;
    size_t len;
    int borrow;
    if (!sess || !sess->archive) return TF_ERR_STATE;
    data = sess->archive->data;
    len = sess->archive->data_len;
    borrow = sess->archive->data_borrowed;
    tf_session_close(sess);
    return open_internal(sess, data, len, borrow);
}

tf_status tf_session_get_archive(tf_session *sess, const tf_archive **out)
{
    if (!sess || !out) return TF_ERR_INVALID_ARG;
    if (!sess->archive) return TF_ERR_STATE;
    *out = sess->archive;
    return TF_OK;
}

int tf_session_is_open(const tf_session *sess)
{
    return sess && sess->archive;
}
