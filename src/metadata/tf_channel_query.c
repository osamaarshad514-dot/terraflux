#include "tf_session_internal.h"
#include "terraflux/tf_metadata.h"
#include "tf_format_internal.h"
#include <string.h>

tf_status tf_metadata_channel_count(tf_session *sess, uint32_t *count)
{
    if (!sess || !sess->archive || !count) return TF_ERR_INVALID_ARG;
    *count = sess->archive->sections.channels.count;
    return TF_OK;
}

static void fill_channel_info(const tf_channel_def *c, const tf_strtab *st,
                              tf_channel_info *info)
{
    memset(info, 0, sizeof(*info));
    info->channel_id = c->id;
    strncpy(info->name, tf_strtab_get(st, c->name_idx), sizeof(info->name) - 1);
    strncpy(info->unit, tf_strtab_get(st, c->unit_idx), sizeof(info->unit) - 1);
    info->calibration_offset = c->cal_offset;
    info->calibration_scale = c->cal_scale;
    info->sample_rate_hz = c->rate_hz;
}

tf_status tf_metadata_channel_at(tf_session *sess, uint32_t index, tf_channel_info *info)
{
    tf_channel_table *ct;
    const tf_strtab *st;
    if (!sess || !sess->archive || !info) return TF_ERR_INVALID_ARG;
    ct = &sess->archive->sections.channels;
    if (index >= ct->count) return TF_ERR_NOT_FOUND;
    st = &sess->archive->sections.strtab;
    fill_channel_info(&ct->channels[index], st, info);
    return TF_OK;
}

tf_status tf_metadata_channel_by_id(tf_session *sess, uint32_t id, tf_channel_info *info)
{
    tf_channel_table *ct;
    uint32_t i;
    if (!sess || !sess->archive || !info) return TF_ERR_INVALID_ARG;
    ct = &sess->archive->sections.channels;
    for (i = 0; i < ct->count; i++) {
        if (ct->channels[i].id == id)
            return tf_metadata_channel_at(sess, i, info);
    }
    return TF_ERR_NOT_FOUND;
}
