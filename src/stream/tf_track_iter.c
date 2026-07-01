#include "tf_session_internal.h"
#include "terraflux/tf_errors.h"

tf_status tf_track_iter_segment_count(tf_session *sess, uint32_t *count)
{
    if (!sess || !sess->archive || !count) return TF_ERR_INVALID_ARG;
    *count = sess->archive->sections.tracks.count;
    return TF_OK;
}

tf_status tf_track_iter_point_at(tf_session *sess, uint32_t seg, uint32_t pt,
                                 double *lat, double *lon)
{
    tf_track_table *tt;
    if (!sess || !sess->archive) return TF_ERR_STATE;
    tt = &sess->archive->sections.tracks;
    if (seg >= tt->count) return TF_ERR_NOT_FOUND;
    if (pt >= tt->segments[seg].point_count) return TF_ERR_NOT_FOUND;
    if (lat) *lat = tt->segments[seg].points[pt].lat;
    if (lon) *lon = tt->segments[seg].points[pt].lon;
    return TF_OK;
}
