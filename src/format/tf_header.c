#include <string.h>
#include "tf_format_internal.h"
#include "core/tf_endian.h"
#include "util/tf_crc32.h"

tf_status tf_header_parse_v2(tf_bufio *io, tf_archive_header *hdr)
{
    uint8_t raw[TF_V2_HEADER_SIZE - 4];
    uint32_t crc;

    if (!io || !hdr)
        return TF_ERR_INVALID_ARG;
    if (tf_bufio_read(io, hdr->magic, 4) != TF_OK)
        return TF_ERR_TRUNCATED;
    if (memcmp(hdr->magic, TF_MAGIC_V2, 4) != 0)
        return TF_ERR_FORMAT;

    if (tf_bufio_read(io, raw, sizeof(raw)) != TF_OK)
        return TF_ERR_TRUNCATED;

    hdr->format_version = tf_read_u16_le(raw);
    hdr->header_flags = tf_read_u16_le(raw + 2);
    hdr->created_utc = tf_read_u64_le(raw + 4);
    hdr->file_size = tf_read_u64_le(raw + 12);
    hdr->section_count = tf_read_u32_le(raw + 20);
    hdr->header_crc32 = tf_read_u32_le(raw + 24);

    if (hdr->section_count > TF_MAX_SECTIONS)
        return TF_ERR_FORMAT;

    crc = tf_crc32(raw, 24);
    if (crc != hdr->header_crc32)
        return TF_ERR_CHECKSUM;

    return TF_OK;
}

tf_status tf_header_parse_v1(tf_bufio *io, tf_archive_header *hdr)
{
    uint8_t raw[TF_V1_HEADER_SIZE - 4];

    if (!io || !hdr)
        return TF_ERR_INVALID_ARG;
    if (tf_bufio_read(io, hdr->magic, 4) != TF_OK)
        return TF_ERR_TRUNCATED;
    if (memcmp(hdr->magic, TF_MAGIC_V1, 4) != 0)
        return TF_ERR_FORMAT;

    if (tf_bufio_read(io, raw, sizeof(raw)) != TF_OK)
        return TF_ERR_TRUNCATED;

    hdr->format_version = tf_read_u16_le(raw);
    hdr->header_flags = tf_read_u16_le(raw + 2);
    hdr->created_utc = tf_read_u64_le(raw + 4);
    hdr->file_size = tf_read_u64_le(raw + 12);
    hdr->section_count = tf_read_u32_le(raw + 20);
    hdr->header_crc32 = 0;

    if (hdr->section_count > TF_MAX_SECTIONS)
        return TF_ERR_FORMAT;

    return TF_OK;
}
