#ifndef TERRAFLUX_TF_METADATA_H
#define TERRAFLUX_TF_METADATA_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;

typedef struct tf_field_info {
    char     field_id[64];
    char     operator_name[128];
    char     crop_type[32];
    double   area_hectares;
    uint32_t season_year;
    uint32_t channel_count;
} tf_field_info;

typedef struct tf_channel_info {
    uint32_t channel_id;
    char     name[64];
    char     unit[16];
    double   calibration_offset;
    double   calibration_scale;
    uint32_t sample_rate_hz;
} tf_channel_info;

tf_status tf_metadata_field_info(tf_session *sess, tf_field_info *info);
tf_status tf_metadata_channel_count(tf_session *sess, uint32_t *count);
tf_status tf_metadata_channel_at(tf_session *sess, uint32_t index, tf_channel_info *info);
tf_status tf_metadata_channel_by_id(tf_session *sess, uint32_t id, tf_channel_info *info);

#ifdef __cplusplus
}
#endif

#endif
