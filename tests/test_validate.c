#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <assert.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_session *s = NULL;
    tf_validate_report r;
    FILE *f;
    long sz;
    uint8_t *data;

    f = fopen(argv[1], "rb");
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)sz);
    fread(data, 1, (size_t)sz, f);
    fclose(f);

    tf_config cfg;
    tf_config_init(&cfg);
    tf_session_create(&cfg, &s);
    tf_session_open_memory(s, data, (size_t)sz);
    memset(&r, 0, sizeof(r));
    tf_validate_structure(s, &r);
    tf_validate_references(s, &r);
    tf_validate_report_free(&r);
    tf_session_destroy(s);
    free(data);
    return 0;
}
