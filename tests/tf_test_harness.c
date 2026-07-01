#include <stdio.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

static int read_file(const char *path, uint8_t **buf, size_t *len)
{
    FILE *f = fopen(path, "rb");
    long sz;
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    if (sz <= 0) { fclose(f); return -1; }
    *buf = malloc((size_t)sz);
    if (!*buf) { fclose(f); return -1; }
    if (fread(*buf, 1, (size_t)sz, f) != (size_t)sz) {
        free(*buf);
        fclose(f);
        return -1;
    }
    fclose(f);
    *len = (size_t)sz;
    return 0;
}

int main(int argc, char **argv)
{
    tf_config cfg;
    tf_session *sess = NULL;
    uint8_t *data = NULL;
    size_t len = 0;
    int rc = 1;

    if (argc < 2) {
        fprintf(stderr, "usage: %s <archive.tfx>\n", argv[0]);
        return 1;
    }
    if (read_file(argv[1], &data, &len) != 0)
        return 1;

    tf_config_init(&cfg);
    cfg.build_index_on_open = 1;
    if (tf_session_create(&cfg, &sess) != TF_OK)
        goto out;
    if (tf_session_open_memory(sess, data, len) != TF_OK)
        goto out;

    rc = 0;
out:
    tf_session_destroy(sess);
    free(data);
    return rc;
}
