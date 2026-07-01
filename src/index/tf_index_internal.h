#ifndef TF_INDEX_INTERNAL_H
#define TF_INDEX_INTERNAL_H

#include <stddef.h>
#include <stdint.h>
#include "terraflux/tf_index.h"
#include "tf_session_internal.h"

struct tf_index {
    tf_index_entry *entries;
    size_t          count;
    size_t          capacity;
    int             sorted_by_time;
};

tf_status tf_index_builder_run(tf_archive *arch, tf_index **out);

#endif
