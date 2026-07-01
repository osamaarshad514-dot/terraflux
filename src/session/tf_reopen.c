#include "tf_session_internal.h"
#include "tf_cache_internal.h"
#include "terraflux/tf_session.h"
#include "terraflux/tf_cache.h"

tf_status tf_session_reopen(tf_session *sess)
{
    tf_status st;
    if (!sess) return TF_ERR_INVALID_ARG;
    if (!sess->archive) return tf_session_reset(sess);
    tf_cache_evict_all(sess);
    st = tf_session_reset(sess);
    return st;
}
