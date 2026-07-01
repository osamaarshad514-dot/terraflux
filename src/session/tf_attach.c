#include "tf_session_internal.h"

tf_status tf_session_attach_index(tf_session *sess, void *index)
{
    if (!sess || !sess->archive) return TF_ERR_STATE;
    if (sess->archive->index_ptr)
        return TF_ERR_STATE;
    sess->archive->index_ptr = index;
    sess->archive->index_built = 1;
    return TF_OK;
}
