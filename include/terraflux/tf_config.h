#ifndef TERRAFLUX_TF_CONFIG_H
#define TERRAFLUX_TF_CONFIG_H

#include <stddef.h>
#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_config {
    uint32_t cache_capacity;
    uint32_t stream_batch_size;
    int      validate_on_open;
    int      build_index_on_open;
    int      allow_legacy_v1;
    int      repair_on_truncated;
    int      trace_level;
    size_t   scratch_bytes;
} tf_config;

void tf_config_init(tf_config *cfg);
void tf_config_set_defaults_v1(tf_config *cfg);

#ifdef __cplusplus
}
#endif

#endif
