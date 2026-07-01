#ifndef TERRAFLUX_TF_FORMAT_H
#define TERRAFLUX_TF_FORMAT_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

#define TF_MAGIC_V2 "TFX2"
#define TF_MAGIC_V1 "TFX1"
#define TF_MAGIC_LEN 4

typedef enum tf_section_kind {
    TF_SEC_NONE = 0,
    TF_SEC_STRT = 1,
    TF_SEC_FMAN = 2,
    TF_SEC_CHAN = 3,
    TF_SEC_WINS = 4,
    TF_SEC_TRAK = 5,
    TF_SEC_PRSC = 6,
    TF_SEC_META = 7,
    TF_SEC_FOOT = 8
} tf_section_kind;

typedef struct tf_section_entry {
    tf_section_kind kind;
    uint32_t        flags;
    uint64_t        offset;
    uint64_t        length;
    uint32_t        crc32;
} tf_section_entry;

#define TF_MAX_SECTIONS 16

typedef struct tf_archive_header {
    char     magic[4];
    uint16_t format_version;
    uint16_t header_flags;
    uint64_t created_utc;
    uint64_t file_size;
    uint32_t section_count;
    uint32_t header_crc32;
} tf_archive_header;

typedef struct tf_parsed_archive {
    tf_archive_header   header;
    tf_section_entry    sections[TF_MAX_SECTIONS];
    uint32_t            section_count;
    uint16_t            format_version;
    int                 is_legacy_v1;
} tf_parsed_archive;

tf_status tf_format_probe(const uint8_t *data, size_t len, int *is_v1, int *is_v2);
const char *tf_section_kind_name(tf_section_kind kind);

#ifdef __cplusplus
}
#endif

#endif
