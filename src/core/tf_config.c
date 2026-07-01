#include "terraflux/tf_config.h"

void tf_config_init(tf_config *cfg)
{
    if (!cfg)
        return;
    cfg->cache_capacity = 64;
    cfg->stream_batch_size = 8;
    cfg->validate_on_open = 0;
    cfg->build_index_on_open = 0;
    cfg->allow_legacy_v1 = 1;
    cfg->repair_on_truncated = 0;
    cfg->trace_level = 0;
    cfg->scratch_bytes = 65536;
}

void tf_config_set_defaults_v1(tf_config *cfg)
{
    tf_config_init(cfg);
    cfg->cache_capacity = 16;
    cfg->build_index_on_open = 1;
    cfg->allow_legacy_v1 = 1;
    cfg->validate_on_open = 1;
}
