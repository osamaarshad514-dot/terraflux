#include <string.h>
#include "tf_format_internal.h"
#include "tf_session_internal.h"
#include "core/tf_diag.h"

extern const tf_section_entry *tf_section_find(const tf_parsed_archive *p, tf_section_kind kind);

void tf_loaded_sections_clear(tf_loaded_sections *sec)
{
    if (!sec) return;
    tf_strtab_clear(&sec->strtab);
    tf_channel_table_clear(&sec->channels);
    tf_window_table_clear(&sec->windows);
    tf_track_table_clear(&sec->tracks);
    tf_presc_table_clear(&sec->presc);
    tf_meta_table_clear(&sec->meta);
    memset(sec, 0, sizeof(*sec));
}

static tf_status load_section_at(tf_bufio *io, const tf_section_entry *e, tf_loaded_sections *sec)
{
    tf_status st;
    if (e->offset + e->length > io->len)
        return TF_ERR_SECTION;
    st = tf_bufio_seek(io, (size_t)e->offset);
    if (st != TF_OK) return st;
    switch (e->kind) {
    case TF_SEC_STRT: return tf_strtab_load(io, (size_t)e->length, &sec->strtab);
    case TF_SEC_FMAN:
        st = tf_manifest_load(io, (size_t)e->length, &sec->strtab, &sec->manifest);
        if (st == TF_OK) sec->has_manifest = 1;
        return st;
    case TF_SEC_CHAN: return tf_chandef_load(io, (size_t)e->length, &sec->strtab, &sec->channels);
    case TF_SEC_WINS: return tf_window_load(io, (size_t)e->length, &sec->windows);
    case TF_SEC_TRAK: return tf_track_load(io, (size_t)e->length, &sec->tracks);
    case TF_SEC_PRSC: return tf_presc_load(io, (size_t)e->length, &sec->presc);
    case TF_SEC_META: return tf_meta_load(io, (size_t)e->length, &sec->meta);
    case TF_SEC_FOOT:
        st = tf_footer_verify(io, (size_t)e->length, NULL, &sec->footer_crc);
        if (st == TF_OK) sec->has_footer = 1;
        return st;
    default: return TF_ERR_UNSUPPORTED;
    }
}

tf_status tf_parser_load_archive(const uint8_t *data, size_t len, int allow_v1,
                                 tf_archive *arch)
{
    tf_bufio io;
    tf_status st;
    uint32_t i;
    int is_v1 = 0, is_v2 = 0;

    if (!data || !arch || len < TF_V1_HEADER_SIZE)
        return TF_ERR_INVALID_ARG;

    memset(arch, 0, sizeof(*arch));
    arch->data = data;
    arch->data_len = len;

    tf_format_probe(data, len, &is_v1, &is_v2);
    tf_bufio_init(&io, data, len);

    if (is_v2) {
        st = tf_header_parse_v2(&io, &arch->parsed.header);
        arch->parsed.is_legacy_v1 = 0;
    } else if (is_v1 && allow_v1) {
        st = tf_header_parse_v1(&io, &arch->parsed.header);
        arch->parsed.is_legacy_v1 = 1;
    } else {
        return TF_ERR_VERSION;
    }
    if (st != TF_OK) return st;

    arch->parsed.format_version = arch->parsed.header.format_version;
    st = tf_section_dir_read(&io, &arch->parsed, arch->parsed.header.section_count);
    if (st != TF_OK) return st;

    for (i = 0; i < arch->parsed.section_count; i++) {
        const tf_section_entry *e = &arch->parsed.sections[i];
        if (e->kind == TF_SEC_FOOT) continue;
        st = load_section_at(&io, e, &arch->sections);
        if (st != TF_OK) {
            tf_diag_warn("section %s load failed: %s\n",
                         tf_section_kind_name(e->kind), tf_strerror(st));
            if (st == TF_ERR_TRUNCATED)
                return st;
        }
    }

    {
        const tf_section_entry *foot = tf_section_find(&arch->parsed, TF_SEC_FOOT);
        if (foot) {
            st = load_section_at(&io, foot, &arch->sections);
            if (st == TF_ERR_CHECKSUM)
                tf_diag_warn("footer checksum mismatch\n");
        }
    }
    return TF_OK;
}
