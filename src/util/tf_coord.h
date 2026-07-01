#ifndef TF_COORD_H
#define TF_COORD_H
#include <stddef.h>
double tf_coord_haversine_km(double lat1, double lon1, double lat2, double lon2);
void tf_coord_centroid(const double *lats, const double *lons, size_t n,
                       double *out_lat, double *out_lon);
#endif
