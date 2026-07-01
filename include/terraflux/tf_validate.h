#ifndef TERRAFLUX_TF_VALIDATE_H
#define TERRAFLUX_TF_VALIDATE_H

#include <stddef.h>
#include "terraflux/tf_errors.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;

typedef struct tf_validate_report {
    size_t   warning_count;
    size_t   error_count;
    char    *messages;
    size_t   messages_len;
} tf_validate_report;

tf_status tf_validate_structure(tf_session *sess, tf_validate_report *report);
tf_status tf_validate_references(tf_session *sess, tf_validate_report *report);
tf_status tf_validate_semantic(tf_session *sess, tf_validate_report *report);
void      tf_validate_report_free(tf_validate_report *report);

#ifdef __cplusplus
}
#endif

#endif
