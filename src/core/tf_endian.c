#include <string.h>
#include "core/tf_internal.h"

uint16_t tf_read_u16_le(const uint8_t *p)
{
    return (uint16_t)p[0] | ((uint16_t)p[1] << 8);
}

uint32_t tf_read_u32_le(const uint8_t *p)
{
    return (uint32_t)p[0] | ((uint32_t)p[1] << 8) |
           ((uint32_t)p[2] << 16) | ((uint32_t)p[3] << 24);
}

uint64_t tf_read_u64_le(const uint8_t *p)
{
    uint64_t lo = tf_read_u32_le(p);
    uint64_t hi = tf_read_u32_le(p + 4);
    return lo | (hi << 32);
}

void tf_write_u16_le(uint8_t *p, uint16_t v)
{
    p[0] = (uint8_t)(v & 0xff);
    p[1] = (uint8_t)((v >> 8) & 0xff);
}

void tf_write_u32_le(uint8_t *p, uint32_t v)
{
    p[0] = (uint8_t)(v & 0xff);
    p[1] = (uint8_t)((v >> 8) & 0xff);
    p[2] = (uint8_t)((v >> 16) & 0xff);
    p[3] = (uint8_t)((v >> 24) & 0xff);
}

void tf_write_u64_le(uint8_t *p, uint64_t v)
{
    tf_write_u32_le(p, (uint32_t)(v & 0xffffffffu));
    tf_write_u32_le(p + 4, (uint32_t)(v >> 32));
}

float tf_read_f32_le(const uint8_t *p)
{
    float f;
    memcpy(&f, p, sizeof(f));
    return f;
}

double tf_read_f64_le(const uint8_t *p)
{
    double d;
    memcpy(&d, p, sizeof(d));
    return d;
}

void tf_write_f32_le(uint8_t *p, float v)
{
    memcpy(p, &v, sizeof(v));
}

void tf_write_f64_le(uint8_t *p, double v)
{
    memcpy(p, &v, sizeof(v));
}
