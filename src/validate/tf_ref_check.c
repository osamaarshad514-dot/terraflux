#include "tf_session_internal.h"
#include "terraflux/tf_validate.h"
#include "tf_format_internal.h"

tf_status tf_validate_references(tf_session *sess, tf_validate_report *report)
{
    tf_loaded_sections *sec;
    uint32_t i;
    if (!sess || !sess->archive || !report) return TF_ERR_INVALID_ARG;
    sec = &sess->archive->sections;
    for (i = 0; i < sec->windows.count; i++) {
        tf_window_record *w = &sec->windows.windows[i];
        if (w->track_ref >= sec->tracks.count) {
            report->error_count++;
        }
        if (w->meta_ref >= sec->meta.count && sec->meta.count > 0) {
            report->warning_count++;
        }
        if (w->payload_off + w->payload_len > sec->windows.payload_len) {
            report->error_count++;
        }
    }
    return report->error_count ? TF_ERR_REFERENCE : TF_OK;
}
