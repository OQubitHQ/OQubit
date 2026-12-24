#ifndef OQUBIT_DENSITY_MATRIX_H
#define OQUBIT_DENSITY_MATRIX_H
#include <stddef.h>
#include <complex.h>
#include <qubit.h>
#ifdef __cplusplus
extern "C" {
#endif
typedef struct {
    oq_complex *data;
    size_t dimension;
} DensityMatrix;
DensityMatrix *density_matrix_create(size_t dimension);
DensityMatrix *density_matrix_from_qubit(const Qubit *q);
oq_complex density_matrix_get(const DensityMatrix *rho,size_t row,size_t col);
void density_matrix_set(DensityMatrix *rho,size_t row,size_t col,oq_complex value);
DensityMatrix *density_matrix_copy(const DensityMatrix *rho);
double density_matrix_trace(const DensityMatrix *rho);
void density_matrix_free(DensityMatrix *rho);
#ifdef __cplusplus
}
#endif
#endif