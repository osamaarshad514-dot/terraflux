#include "tf_index_internal.h"

tf_status tf_index_query_channel(tf_index *idx, uint32_t channel_id,
                                 const tf_index_entry **entries, size_t *count)
{
    size_t i, n = 0;
    if (!idx || !entries || !count) return TF_ERR_INVALID_ARG;
    *entries = idx->entries;
    for (i = 0; i < idx->count; i++) {
        if (idx->entries[i].channel_id & channel_id)
            n++;
    }
    *count = n;
    return TF_OK;
}
