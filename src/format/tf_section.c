#include "tf_format_internal.h"

tf_status tf_section_dir_read(tf_bufio *io, tf_parsed_archive *parsed, uint32_t count)
{
    uint32_t i;

    if (!io || !parsed)
        return TF_ERR_INVALID_ARG;

    parsed->section_count = 0;
    for (i = 0; i < count; i++) {
        tf_section_entry *e;
        uint32_t kind_u32;

        if (parsed->section_count >= TF_MAX_SECTIONS)
            return TF_ERR_SECTION;

        e = &parsed->sections[parsed->section_count];
        if (tf_bufio_read_u32(io, &kind_u32) != TF_OK)
            return TF_ERR_TRUNCATED;
        e->kind = (tf_section_kind)kind_u32;
        if (tf_bufio_read_u32(io, &e->flags) != TF_OK)
            return TF_ERR_TRUNCATED;
        if (tf_bufio_read_u64(io, &e->offset) != TF_OK)
            return TF_ERR_TRUNCATED;
        if (tf_bufio_read_u64(io, &e->length) != TF_OK)
            return TF_ERR_TRUNCATED;
        if (tf_bufio_read_u32(io, &e->crc32) != TF_OK)
            return TF_ERR_TRUNCATED;
        if (tf_bufio_skip(io, 4) != TF_OK)
            return TF_ERR_TRUNCATED;
        parsed->section_count++;
    }
    return TF_OK;
}

const tf_section_entry *tf_section_find(const tf_parsed_archive *p, tf_section_kind kind)
{
    uint32_t i;
    if (!p)
        return NULL;
    for (i = 0; i < p->section_count; i++) {
        if (p->sections[i].kind == kind)
            return &p->sections[i];
    }
    return NULL;
}
