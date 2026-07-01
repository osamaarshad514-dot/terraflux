#include <stdio.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_config cfg;
    tf_session *sess = NULL;
    tf_field_info field;
    uint32_t i, n;
    FILE *f;
    long sz;
    uint8_t *data;

    if (argc < 2) {
        fprintf(stderr, "usage: %s <archive.tfx>\n", argv[0]);
        return 1;
    }

    f = fopen(argv[1], "rb");
    if (!f) return 1;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)sz);
    fread(data, 1, (size_t)sz, f);
    fclose(f);

    tf_config_init(&cfg);
    tf_session_create(&cfg, &sess);
    if (tf_session_open_memory(sess, data, (size_t)sz) != TF_OK) {
        fprintf(stderr, "failed to open archive\n");
        return 1;
    }

    if (tf_metadata_field_info(sess, &field) == TF_OK) {
        printf("Field: %s (%s, %.1f ha)\n", field.field_id, field.crop_type, field.area_hectares);
    }

    tf_metadata_channel_count(sess, &n);
    for (i = 0; i < n; i++) {
        tf_channel_info ch;
        if (tf_metadata_channel_at(sess, i, &ch) == TF_OK)
            printf("  ch%u: %s [%s]\n", ch.channel_id, ch.name, ch.unit);
    }

    tf_session_destroy(sess);
    free(data);
    return 0;
}
