#include "terraflux/tf_compat.h"

const char *tf_compat_format_name(int is_v1)
{
    return is_v1 ? "TFX1" : "TFX2";
}
