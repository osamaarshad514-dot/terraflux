#include "tf_session_internal.h"
#include "terraflux/tf_errors.h"

typedef struct tf_archive_stats {
    uint32_t window_count;
    uint32_t channel_count;
    uint32_t track_segments;
    uint64_t total_payload_bytes;
} tf_archive_stats;

tf_status tf_metadata_archive_stats(tf_session *sess, tf_archive_stats *stats)
{
    if (!sess || !sess->archive || !stats) return TF_ERR_INVALID_ARG;
    stats->window_count = sess->archive->sections.windows.count;
    stats->channel_count = sess->archive->sections.channels.count;
    stats->track_segments = sess->archive->sections.tracks.count;
    stats->total_payload_bytes = sess->archive->sections.windows.payload_len;
    return TF_OK;
}
