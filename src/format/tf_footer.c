#include "tf_format_internal.h"
#include "util/tf_crc32.h"

tf_status tf_footer_verify(tf_bufio *io, size_t sec_len, const tf_parsed_archive *parsed, uint32_t *crc_out)
{
    uint32_t stored, computed = 0;
    uint32_t i;
    if (!io || !parsed) return TF_ERR_INVALID_ARG;
    if (sec_len < 8) return TF_ERR_TRUNCATED;
    if (tf_bufio_read_u32(io, &stored) != TF_OK) return TF_ERR_TRUNCATED;
    for (i = 0; i < parsed->section_count; i++) {
        const tf_section_entry *e = &parsed->sections[i];
        if (e->kind == TF_SEC_FOOT) continue;
        computed ^= e->crc32;
    }
    if (crc_out) *crc_out = stored;
    if (stored != 0 && computed != stored)
        return TF_ERR_CHECKSUM;
    return TF_OK;
}
