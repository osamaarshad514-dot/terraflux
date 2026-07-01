#include "tf_index_internal.h"
#include "util/tf_coord.h"

tf_status tf_index_query_bbox(tf_index *idx, double lat_min, double lat_max,
                              double lon_min, double lon_max,
                              const tf_index_entry **entries, size_t *count)
{
    size_t i, n = 0;
    if (!idx || !entries || !count) return TF_ERR_INVALID_ARG;
    *entries = idx->entries;
    for (i = 0; i < idx->count; i++) {
        if (idx->entries[i].centroid_lat >= lat_min &&
            idx->entries[i].centroid_lat <= lat_max &&
            idx->entries[i].centroid_lon >= lon_min &&
            idx->entries[i].centroid_lon <= lon_max)
            n++;
    }
    *count = n;
    return TF_OK;
}
