#include <stdio.h>
#include <stdlib.h>
#include <assert.h>
#include "terraflux/terraflux.h"

static int load(const char *p, uint8_t **d, size_t *n)
{
    FILE *f = fopen(p, "rb");
    long sz;
    if (!f) return -1;
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    *d = malloc((size_t)sz);
    fread(*d, 1, (size_t)sz, f);
    fclose(f);
    *n = (size_t)sz;
    return 0;
}

int main(int argc, char **argv)
{
    tf_config cfg;
    tf_session *s = NULL;
    uint8_t *data;
    size_t len;
    const tf_archive *arch;

    assert(argc > 1);
    load(argv[1], &data, &len);
    tf_config_init(&cfg);
    assert(tf_session_create(&cfg, &s) == TF_OK);
    assert(tf_session_open_memory(s, data, len) == TF_OK);
    assert(tf_session_get_archive(s, &arch) == TF_OK);
    assert(arch != NULL);
    tf_session_reopen(s);
    assert(tf_session_is_open(s));
    tf_session_destroy(s);
    free(data);
    return 0;
}
