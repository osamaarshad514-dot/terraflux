#include "tf_session_internal.h"
#include "terraflux/tf_validate.h"

tf_status tf_validate_semantic(tf_session *sess, tf_validate_report *report)
{
    tf_field_manifest *m;
    if (!sess || !sess->archive || !report) return TF_ERR_INVALID_ARG;
    if (!sess->archive->sections.has_manifest) {
        report->warning_count++;
        return TF_OK;
    }
    m = &sess->archive->sections.manifest;
    if (m->area_ha < 0.0f || m->area_ha > 50000.0f) {
        report->warning_count++;
    }
    if (m->season_year < 1990 || m->season_year > 2100) {
        report->warning_count++;
    }
    return TF_OK;
}
