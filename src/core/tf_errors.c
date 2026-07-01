#include "terraflux/tf_errors.h"

const char *tf_strerror(tf_status code)
{
    switch (code) {
    case TF_OK: return "success";
    case TF_ERR_INVALID_ARG: return "invalid argument";
    case TF_ERR_NO_MEMORY: return "out of memory";
    case TF_ERR_IO: return "I/O error";
    case TF_ERR_FORMAT: return "format error";
    case TF_ERR_VERSION: return "unsupported version";
    case TF_ERR_SECTION: return "section error";
    case TF_ERR_CHECKSUM: return "checksum mismatch";
    case TF_ERR_REFERENCE: return "broken cross-reference";
    case TF_ERR_STATE: return "invalid session state";
    case TF_ERR_NOT_FOUND: return "not found";
    case TF_ERR_TRUNCATED: return "truncated input";
    case TF_ERR_UNSUPPORTED: return "unsupported operation";
    case TF_ERR_RECOVER: return "recovery failed";
    case TF_ERR_PLUGIN: return "plugin callback error";
    default: return "unknown error";
    }
}
