#include <stdio.h>
#include <stdlib.h>
#include "terraflux/terraflux.h"

int main(int argc, char **argv)
{
    tf_config cfg;
    tf_session *sess = NULL;
    tf_serialize_opts opts;
    uint8_t *out = NULL;
    size_t olen = 0;
    FILE *f, *outf;
    long sz;
    uint8_t *data;

    if (argc < 3) {
        fprintf(stderr, "usage: %s <input.tfx> <output.tfx>\n", argv[0]);
        return 1;
    }

    f = fopen(argv[1], "rb");
    fseek(f, 0, SEEK_END);
    sz = ftell(f);
    fseek(f, 0, SEEK_SET);
    data = malloc((size_t)sz);
    fread(data, 1, (size_t)sz, f);
    fclose(f);

    tf_config_init(&cfg);
    cfg.build_index_on_open = 1;
    tf_session_create(&cfg, &sess);
    tf_session_open_memory(sess, data, (size_t)sz);

    tf_serialize_opts_init(&opts);
    opts.include_payload = 1;
    tf_serialize_full(sess, &opts, &out, &olen);

    outf = fopen(argv[2], "wb");
    fwrite(out, 1, olen, outf);
    fclose(outf);

    tf_serialize_free_buffer(out);
    tf_session_destroy(sess);
    free(data);
    return 0;
}
