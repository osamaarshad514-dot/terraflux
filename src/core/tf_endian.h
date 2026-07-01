#ifndef TF_ENDIAN_H
#define TF_ENDIAN_H

#include <stdint.h>

uint16_t tf_read_u16_le(const uint8_t *p);
uint32_t tf_read_u32_le(const uint8_t *p);
uint64_t tf_read_u64_le(const uint8_t *p);
float    tf_read_f32_le(const uint8_t *p);
double   tf_read_f64_le(const uint8_t *p);

void tf_write_u16_le(uint8_t *p, uint16_t v);
void tf_write_u32_le(uint8_t *p, uint32_t v);
void tf_write_u64_le(uint8_t *p, uint64_t v);
void tf_write_f32_le(uint8_t *p, float v);
void tf_write_f64_le(uint8_t *p, double v);

#endif
