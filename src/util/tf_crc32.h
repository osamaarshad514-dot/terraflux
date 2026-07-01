#ifndef TF_CRC32_H
#define TF_CRC32_H
#include <stddef.h>
#include <stdint.h>
uint32_t tf_crc32(const void *data, size_t len);
#endif
