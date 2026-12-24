#include <stdlib.h>
#include <math.h>
#include "density_matrix.h"
DensityMatrix *density_matrix_create(size_t dimension){
    if (dimension == 0) return NULL;
    DensityMatrix *rho = malloc(sizeof(DensityMatrix));
    if (!rho)return NULL;
    rho->data = calloc(dimension * dimension,sizeof(oq_complex));
    if (!rho->data) {
        free(rho);
        return NULL;
    }
    rho->dimension = dimension;
    return rho;
}
DensityMatrix *density_matrix_from_qubit(const Qubit *q){
    if (!q) return NULL;
    DensityMatrix *rho = density_matrix_create(2);
    if (!rho) return NULL;
    oq_complex alpha = qubit_alpha_real(q) + I * qubit_alpha_imag(q);
    oq_complex beta = qubit_beta_real(q) + I * qubit_beta_imag(q);
    rho->data[0] = alpha * conj(alpha);
    rho->data[1] = alpha * conj(beta);
    rho->data[2] = beta * conj(alpha);
    rho->data[3] = beta * conj(beta);
    return rho;
}
oq_complex density_matrix_get(const DensityMatrix *rho,size_t row,size_t col){
    if (!rho || row >= rho->dimension ||col >= rho->dimension) return 0.0;
    return rho->data[row * rho->dimension + col];
}
void density_matrix_set(DensityMatrix *rho,size_t row,size_t col,oq_complex value){
    if (!rho || row >= rho->dimension ||col >= rho->dimension)
        return;
    rho->data[row * rho->dimension + col] = value;
}
DensityMatrix *density_matrix_copy(const DensityMatrix *rho){
    if (!rho) return NULL;
    DensityMatrix *copy = density_matrix_create(rho->dimension);
    if (!copy) return NULL;
    size_t count = rho->dimension * rho->dimension;
    for (size_t i = 0; i < count; i++)
        copy->data[i] = rho->data[i];
    return copy;
}
double density_matrix_trace(const DensityMatrix *rho){
    if (!rho) return 0.0;
    double trace = 0.0;
    for (size_t i = 0; i < rho->dimension; i++)
        trace += creal(rho->data[i * rho->dimension + i]);
    return trace;
}
void density_matrix_free(DensityMatrix *rho){
    if (!rho)return;
    free(rho->data);
    free(rho);
}