#ifndef TF_DIAG_H
#define TF_DIAG_H

void tf_diag_set_level(int level);
void tf_diag_trace(int level, const char *fmt, ...);
void tf_diag_warn(const char *fmt, ...);
void tf_diag_error(const char *fmt, ...);

#endif
