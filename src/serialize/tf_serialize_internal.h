#ifndef TF_SERIALIZE_INTERNAL_H
#define TF_SERIALIZE_INTERNAL_H
#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_errors.h"
#include "core/tf_internal.h"

typedef struct tf_writer {
    uint8_t *buf;
    size_t   len;
    size_t   cap;
} tf_writer;

tf_status tf_writer_init(tf_writer *w, size_t cap);
tf_status tf_writer_append(tf_writer *w, const void *data, size_t n);
void tf_writer_free(tf_writer *w);

#endif
