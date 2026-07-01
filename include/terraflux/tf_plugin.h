#ifndef TERRAFLUX_TF_PLUGIN_H
#define TERRAFLUX_TF_PLUGIN_H

#include <stddef.h>
#include "terraflux/tf_errors.h"
#include "terraflux/tf_stream.h"

#ifdef __cplusplus
extern "C" {
#endif

typedef struct tf_session tf_session;

typedef enum tf_notify_event {
    TF_NOTIFY_OPEN = 1,
    TF_NOTIFY_SECTION_LOADED,
    TF_NOTIFY_INDEX_BUILT,
    TF_NOTIFY_WINDOW,
    TF_NOTIFY_SERIALIZE,
    TF_NOTIFY_CLOSE
} tf_notify_event;

typedef void (*tf_observer_fn)(tf_notify_event event, const void *payload, void *user);

tf_status tf_plugin_register(tf_session *sess, tf_observer_fn fn, void *user);
tf_status tf_plugin_unregister(tf_session *sess, tf_observer_fn fn);

#ifdef __cplusplus
}
#endif

#endif
