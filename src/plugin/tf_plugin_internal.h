#ifndef TF_PLUGIN_INTERNAL_H
#define TF_PLUGIN_INTERNAL_H
#include "tf_session_internal.h"
#include "terraflux/tf_plugin.h"
void tf_plugin_emit(tf_session *sess, tf_notify_event ev, const void *payload);
#endif
