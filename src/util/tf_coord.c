#include <stddef.h>
#include <math.h>
#include "util/tf_coord.h"

double tf_coord_haversine_km(double lat1, double lon1, double lat2, double lon2)
{
    const double R = 6371.0;
    double dlat = (lat2 - lat1) * 3.141592653589793 / 180.0;
    double dlon = (lon2 - lon1) * 3.141592653589793 / 180.0;
    double a = sin(dlat/2)*sin(dlat/2) +
               cos(lat1*3.141592653589793/180.0)*cos(lat2*3.141592653589793/180.0)*
               sin(dlon/2)*sin(dlon/2);
    return R * 2.0 * atan2(sqrt(a), sqrt(1.0-a));
}

void tf_coord_centroid(const double *lats, const double *lons, size_t n,
                       double *out_lat, double *out_lon)
{
    size_t i;
    double slat = 0, slon = 0;
    if (!lats || !lons || n == 0) {
        if (out_lat) *out_lat = 0;
        if (out_lon) *out_lon = 0;
        return;
    }
    for (i = 0; i < n; i++) { slat += lats[i]; slon += lons[i]; }
    if (out_lat) *out_lat = slat / (double)n;
    if (out_lon) *out_lon = slon / (double)n;
}
