#include <stdio.h>
#include "core/tf_diag.h"

void tf_log_init_from_config(int trace_level)
{
    tf_diag_set_level(trace_level);
}
