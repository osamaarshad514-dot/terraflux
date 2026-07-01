#include <stddef.h>
#include <string.h>
#include "terraflux/tf_format.h"

#define TF_ARRAY_SIZE(a) (sizeof(a) / sizeof((a)[0]))

static const struct { tf_section_kind k; const char *n; } kind_names[] = {
    { TF_SEC_STRT, "STRT" },
    { TF_SEC_FMAN, "FMAN" },
    { TF_SEC_CHAN, "CHAN" },
    { TF_SEC_WINS, "WINS" },
    { TF_SEC_TRAK, "TRAK" },
    { TF_SEC_PRSC, "PRSC" },
    { TF_SEC_META, "META" },
    { TF_SEC_FOOT, "FOOT" },
};

const char *tf_section_kind_name(tf_section_kind kind)
{
    size_t i;
    for (i = 0; i < TF_ARRAY_SIZE(kind_names); i++) {
        if (kind_names[i].k == kind)
            return kind_names[i].n;
    }
    return "UNKN";
}

tf_status tf_format_probe(const uint8_t *data, size_t len, int *is_v1, int *is_v2)
{
    if (!data || len < 4)
        return TF_ERR_INVALID_ARG;
    if (is_v1)
        *is_v1 = (memcmp(data, TF_MAGIC_V1, TF_MAGIC_LEN) == 0);
    if (is_v2)
        *is_v2 = (memcmp(data, TF_MAGIC_V2, TF_MAGIC_LEN) == 0);
    return TF_OK;
}
