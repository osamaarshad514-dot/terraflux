#include "tf_plugin_internal.h"

void tf_plugin_emit(tf_session *sess, tf_notify_event ev, const void *payload)
{
    int i;
    if (!sess) return;
    for (i = 0; i < TF_MAX_OBSERVERS; i++) {
        if (sess->observers[i].active && sess->observers[i].fn) {
            sess->observers[i].fn((int)ev, payload, sess->observers[i].user);
        }
    }
}
