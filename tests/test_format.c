#include <assert.h>
#include "terraflux/terraflux.h"

int main(void)
{
    int v1 = 0, v2 = 0;
    uint8_t bad[] = { 0, 1, 2, 3 };
    assert(tf_format_probe(bad, 4, &v1, &v2) == TF_OK);
    assert(!v1 && !v2);
    return 0;
}
