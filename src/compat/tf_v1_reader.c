#include "terraflux/tf_compat.h"
#include "terraflux/tf_format.h"

tf_status tf_compat_detect_legacy(const uint8_t *data, size_t len, int *is_v1)
{
    int v1 = 0, v2 = 0;
    tf_status st = tf_format_probe(data, len, &v1, &v2);
    if (st != TF_OK) return st;
    if (is_v1) *is_v1 = v1 && !v2;
    return TF_OK;
}
