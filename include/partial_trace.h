#ifndef OQUBIT_PARTIAL_TRACE_H
#define OQUBIT_PARTIAL_TRACE_H
#include <stddef.h>
#include "density_matrix.h"
#ifdef __cplusplus
extern "C" {
#endif
DensityMatrix *partial_trace(const DensityMatrix *rho,const size_t *subsystem_dimensions,size_t subsystem_count,const size_t *keep,size_t keep_count);
#ifdef __cplusplus
}
#endif
#endif