#include "tf_session_internal.h"
#include "terraflux/tf_validate.h"
#include "core/tf_internal.h"

static void append_msg(tf_validate_report *r, const char *msg)
{
    size_t ml = strlen(msg);
    char *p = tf_realloc(r->messages, r->messages_len + ml + 2);
    if (!p) return;
    r->messages = p;
    memcpy(r->messages + r->messages_len, msg, ml);
    r->messages_len += ml;
    r->messages[r->messages_len++] = '\n';
    r->messages[r->messages_len] = 0;
}

tf_status tf_validate_structure(tf_session *sess, tf_validate_report *report)
{
    tf_archive *arch;
    uint32_t i;
    if (!sess || !sess->archive || !report) return TF_ERR_INVALID_ARG;
    memset(report, 0, sizeof(*report));
    arch = sess->archive;
    if (arch->data_len < 32) {
        append_msg(report, "file too small");
        report->error_count++;
        return TF_ERR_FORMAT;
    }
    for (i = 0; i < arch->parsed.section_count; i++) {
        const tf_section_entry *e = &arch->parsed.sections[i];
        if (e->offset + e->length > arch->data_len) {
            append_msg(report, "section extends past EOF");
            report->error_count++;
        }
    }
    return report->error_count ? TF_ERR_FORMAT : TF_OK;
}

void tf_validate_report_free(tf_validate_report *report)
{
    if (!report) return;
    tf_free(report->messages);
    memset(report, 0, sizeof(*report));
}
