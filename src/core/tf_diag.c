#include <stdarg.h>
#include <stdio.h>
#include "terraflux/tf_config.h"
#include "core/tf_internal.h"

static int g_trace_level;

void tf_diag_set_level(int level)
{
    g_trace_level = level;
}

void tf_diag_trace(int level, const char *fmt, ...)
{
    va_list ap;

    if (level > g_trace_level)
        return;
    va_start(ap, fmt);
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

void tf_diag_warn(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "terraflux: warning: ");
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}

void tf_diag_error(const char *fmt, ...)
{
    va_list ap;
    va_start(ap, fmt);
    fprintf(stderr, "terraflux: error: ");
    vfprintf(stderr, fmt, ap);
    va_end(ap);
}
