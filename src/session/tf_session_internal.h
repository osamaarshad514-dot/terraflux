#ifndef TF_SESSION_INTERNAL_H
#define TF_SESSION_INTERNAL_H

#include <stddef.h>
#include <stdint.h>
#include <string.h>
#include "core/tf_internal.h"
#include "terraflux/tf_config.h"
#include "terraflux/tf_format.h"
#include "tf_format_internal.h"
#include "tf_io_internal.h"

#define TF_MAX_OBSERVERS 8

typedef struct tf_observer_slot {
    void (*fn)(int event, const void *payload, void *user);
    void *user;
    int   active;
} tf_observer_slot;

typedef struct tf_archive {
    tf_parsed_archive    parsed;
    tf_loaded_sections   sections;
    const uint8_t       *data;
    size_t               data_len;
    int                  data_borrowed;
    uint8_t             *owned_data;
    int                  index_built;
    void                *index_ptr;
    int                  warmed;
} tf_archive;

struct tf_session {
    tf_config         cfg;
    tf_archive       *archive;
    tf_observer_slot  observers[TF_MAX_OBSERVERS];
    uint8_t          *scratch;
    size_t            scratch_len;
    void             *window_cache;
    void             *derived_cache;
    int               generation;
    int               warmed;
};

typedef struct tf_session tf_session;

#endif
