#include "tf_index_internal.h"
#include "util/tf_time.h"

tf_status tf_index_query_time(tf_index *idx, uint64_t start, uint64_t end,
                              const tf_index_entry **entries, size_t *count)
{
    size_t i, n = 0;
    if (!idx || !entries || !count) return TF_ERR_INVALID_ARG;
    *entries = idx->entries;
    for (i = 0; i < idx->count; i++) {
        if (tf_time_in_range(idx->entries[i].start_utc, start, end) ||
            tf_time_in_range(idx->entries[i].end_utc, start, end))
            n++;
    }
    *count = n;
    return TF_OK;
}
