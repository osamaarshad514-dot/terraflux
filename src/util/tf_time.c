#include <stdint.h>

int tf_time_in_range(uint64_t t, uint64_t start, uint64_t end)
{
    return t >= start && t <= end;
}

uint64_t tf_time_window_duration(uint64_t start, uint64_t end)
{
    if (end < start) return 0;
    return end - start;
}
