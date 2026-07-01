#include "tf_session_internal.h"
#include "terraflux/tf_recover.h"

int tf_recover_detect_truncation(tf_session *sess)
{
    tf_archive *arch;
    uint32_t i;
    if (!sess || !sess->archive) return 0;
    arch = sess->archive;
    for (i = 0; i < arch->parsed.section_count; i++) {
        if (arch->parsed.sections[i].offset + arch->parsed.sections[i].length > arch->data_len)
            return 1;
    }
    return 0;
}
