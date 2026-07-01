#include "tf_format_internal.h"

tf_status tf_manifest_load(tf_bufio *io, size_t sec_len, const tf_strtab *st, tf_field_manifest *out)
{
    uint32_t magic;
    if (!io || !out || sec_len < 24) return TF_ERR_INVALID_ARG;
    (void)st;
    if (tf_bufio_read_u32(io, &magic) != TF_OK) return TF_ERR_TRUNCATED;
    if (magic != 0x464D414E) return TF_ERR_FORMAT;
    if (tf_bufio_read_u32(io, &out->field_id_idx) != TF_OK) return TF_ERR_TRUNCATED;
    if (tf_bufio_read_u32(io, &out->operator_idx) != TF_OK) return TF_ERR_TRUNCATED;
    if (tf_bufio_read_u32(io, &out->crop_idx) != TF_OK) return TF_ERR_TRUNCATED;
    if (tf_bufio_read(io, &out->area_ha, 4) != TF_OK) return TF_ERR_TRUNCATED;
    if (tf_bufio_read_u32(io, &out->season_year) != TF_OK) return TF_ERR_TRUNCATED;
    if (tf_bufio_read_u32(io, &out->flags) != TF_OK) return TF_ERR_TRUNCATED;
    return TF_OK;
}
