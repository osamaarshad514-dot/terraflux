#include "tf_plugin_internal.h"

tf_status tf_plugin_register(tf_session *sess, tf_observer_fn fn, void *user)
{
    int i;
    if (!sess || !fn) return TF_ERR_INVALID_ARG;
    for (i = 0; i < TF_MAX_OBSERVERS; i++) {
        if (!sess->observers[i].active) {
            sess->observers[i].fn = (void (*)(int, const void *, void *))fn;
            sess->observers[i].user = user;
            sess->observers[i].active = 1;
            return TF_OK;
        }
    }
    return TF_ERR_PLUGIN;
}

tf_status tf_plugin_unregister(tf_session *sess, tf_observer_fn fn)
{
    int i;
    if (!sess || !fn) return TF_ERR_INVALID_ARG;
    for (i = 0; i < TF_MAX_OBSERVERS; i++) {
        if (sess->observers[i].active &&
            sess->observers[i].fn == (void (*)(int, const void *, void *))fn) {
            sess->observers[i].active = 0;
            return TF_OK;
        }
    }
    return TF_ERR_NOT_FOUND;
}
