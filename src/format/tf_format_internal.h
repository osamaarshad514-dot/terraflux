#ifndef TF_FORMAT_INTERNAL_H
#define TF_FORMAT_INTERNAL_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "core/tf_internal.h"
#include "terraflux/tf_format.h"
#include "terraflux/tf_errors.h"
#include "tf_io_internal.h"

#define TF_V2_HEADER_SIZE 48
#define TF_V1_HEADER_SIZE 32
#define TF_SECTION_DIR_ENTRY_SIZE 32

typedef struct tf_strtab {
    char    **strings;
    uint32_t  count;
    uint32_t  capacity;
    uint8_t  *blob;
    size_t    blob_len;
} tf_strtab;

typedef struct tf_channel_def {
    uint32_t id;
    uint32_t name_idx;
    uint32_t unit_idx;
    float    cal_offset;
    float    cal_scale;
    uint32_t rate_hz;
    uint32_t flags;
} tf_channel_def;

typedef struct tf_channel_table {
    tf_channel_def *channels;
    uint32_t        count;
} tf_channel_table;

typedef struct tf_window_record {
    uint64_t window_id;
    uint64_t start_utc;
    uint64_t end_utc;
    uint32_t channel_mask;
    uint32_t sample_count;
    uint32_t payload_off;
    uint32_t payload_len;
    uint32_t track_ref;
    uint32_t meta_ref;
} tf_window_record;

typedef struct tf_window_table {
    tf_window_record *windows;
    uint32_t          count;
    uint8_t          *payload_blob;
    size_t            payload_len;
} tf_window_table;

typedef struct tf_track_point {
    double lat;
    double lon;
    float  elevation;
    uint64_t timestamp;
} tf_track_point;

typedef struct tf_track_segment {
    uint32_t        id;
    uint32_t        point_off;
    uint32_t        point_count;
    tf_track_point *points;
} tf_track_segment;

typedef struct tf_track_table {
    tf_track_segment *segments;
    uint32_t          count;
} tf_track_table;

typedef struct tf_field_manifest {
    uint32_t field_id_idx;
    uint32_t operator_idx;
    uint32_t crop_idx;
    float    area_ha;
    uint32_t season_year;
    uint32_t flags;
} tf_field_manifest;

typedef struct tf_presc_zone {
    uint32_t zone_id;
    uint32_t name_idx;
    float    target_rate;
    uint32_t polygon_off;
    uint32_t vertex_count;
} tf_presc_zone;

typedef struct tf_presc_table {
    tf_presc_zone *zones;
    uint32_t       count;
    float         *vertices;
    uint32_t       vertex_count;
} tf_presc_table;

typedef struct tf_meta_block {
    uint32_t key_idx;
    uint32_t value_idx;
    uint32_t flags;
} tf_meta_block;

typedef struct tf_meta_table {
    tf_meta_block *blocks;
    uint32_t       count;
} tf_meta_table;

typedef struct tf_loaded_sections {
    tf_strtab          strtab;
    tf_field_manifest  manifest;
    int                has_manifest;
    tf_channel_table   channels;
    tf_window_table    windows;
    tf_track_table     tracks;
    tf_presc_table     presc;
    tf_meta_table      meta;
    int                has_footer;
    uint32_t           footer_crc;
} tf_loaded_sections;

tf_status tf_header_parse_v2(tf_bufio *io, tf_archive_header *hdr);
tf_status tf_header_parse_v1(tf_bufio *io, tf_archive_header *hdr);
tf_status tf_section_dir_read(tf_bufio *io, tf_parsed_archive *parsed, uint32_t count);
tf_status tf_strtab_load(tf_bufio *io, size_t sec_len, tf_strtab *out);
tf_status tf_manifest_load(tf_bufio *io, size_t sec_len, const tf_strtab *st, tf_field_manifest *out);
tf_status tf_chandef_load(tf_bufio *io, size_t sec_len, const tf_strtab *st, tf_channel_table *out);
tf_status tf_window_load(tf_bufio *io, size_t sec_len, tf_window_table *out);
tf_status tf_track_load(tf_bufio *io, size_t sec_len, tf_track_table *out);
tf_status tf_presc_load(tf_bufio *io, size_t sec_len, tf_presc_table *out);
tf_status tf_meta_load(tf_bufio *io, size_t sec_len, tf_meta_table *out);
tf_status tf_footer_verify(tf_bufio *io, size_t sec_len, const tf_parsed_archive *parsed, uint32_t *crc_out);

void tf_strtab_clear(tf_strtab *st);
void tf_channel_table_clear(tf_channel_table *t);
void tf_window_table_clear(tf_window_table *t);
void tf_track_table_clear(tf_track_table *t);
void tf_presc_table_clear(tf_presc_table *t);
void tf_meta_table_clear(tf_meta_table *t);
void tf_loaded_sections_clear(tf_loaded_sections *sec);

const char *tf_strtab_get(const tf_strtab *st, uint32_t idx);

struct tf_archive;
tf_status tf_parser_load_archive(const uint8_t *data, size_t len, int allow_v1,
                                 struct tf_archive *arch);
const tf_section_entry *tf_section_find(const tf_parsed_archive *p, tf_section_kind kind);

#endif
