#include "terraflux/tf_version.h"

const char *tf_version_string(void)
{
    return TF_VERSION_STRING;
}

int tf_version_at_least(int major, int minor, int patch)
{
    if (major < TF_VERSION_MAJOR) return 0;
    if (major > TF_VERSION_MAJOR) return 1;
    if (minor < TF_VERSION_MINOR) return 0;
    if (minor > TF_VERSION_MINOR) return 1;
    return patch <= TF_VERSION_PATCH;
}
