#include "tf_session_internal.h"
#include "terraflux/tf_metadata.h"
#include "tf_format_internal.h"
#include <string.h>

tf_status tf_metadata_field_info(tf_session *sess, tf_field_info *info)
{
    tf_field_manifest *m;
  const tf_strtab *st;
    if (!sess || !sess->archive || !info) return TF_ERR_INVALID_ARG;
    if (!sess->archive->sections.has_manifest) return TF_ERR_NOT_FOUND;
    m = &sess->archive->sections.manifest;
    st = &sess->archive->sections.strtab;
    memset(info, 0, sizeof(*info));
    strncpy(info->field_id, tf_strtab_get(st, m->field_id_idx), sizeof(info->field_id) - 1);
    strncpy(info->operator_name, tf_strtab_get(st, m->operator_idx), sizeof(info->operator_name) - 1);
    strncpy(info->crop_type, tf_strtab_get(st, m->crop_idx), sizeof(info->crop_type) - 1);
    info->area_hectares = m->area_ha;
    info->season_year = m->season_year;
    info->channel_count = sess->archive->sections.channels.count;
    return TF_OK;
}
