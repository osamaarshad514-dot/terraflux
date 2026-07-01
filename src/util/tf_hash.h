#ifndef TF_HASH_H
#define TF_HASH_H
#include <stdint.h>
#include <stddef.h>
uint32_t tf_hash_u64(uint64_t v);
uint32_t tf_hash_bytes(const void *data, size_t len);
#endif
