#ifndef TERRAFLUX_TF_ERRORS_H
#define TERRAFLUX_TF_ERRORS_H

#ifdef __cplusplus
extern "C" {
#endif

typedef enum tf_status {
    TF_OK = 0,
    TF_ERR_INVALID_ARG = -1,
    TF_ERR_NO_MEMORY = -2,
    TF_ERR_IO = -3,
    TF_ERR_FORMAT = -4,
    TF_ERR_VERSION = -5,
    TF_ERR_SECTION = -6,
    TF_ERR_CHECKSUM = -7,
    TF_ERR_REFERENCE = -8,
    TF_ERR_STATE = -9,
    TF_ERR_NOT_FOUND = -10,
    TF_ERR_TRUNCATED = -11,
    TF_ERR_UNSUPPORTED = -12,
    TF_ERR_RECOVER = -13,
    TF_ERR_PLUGIN = -14
} tf_status;

const char *tf_strerror(tf_status code);

#ifdef __cplusplus
}
#endif

#endif
