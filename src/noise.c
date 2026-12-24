#include <stdlib.h>
#include <complex.h>
#include <math.h>
#include "noise.h"
static DensityMatrix *apply_kraus(const DensityMatrix *rho,const oq_complex operators[][2][2],size_t count){
    if (rho == NULL || rho->data == NULL ||rho->dimension != 2 || count == 0) return NULL;
    DensityMatrix *result = density_matrix_create(2);
    if (result == NULL) return NULL;
    for (size_t n = 0; n < count; n++) {
        oq_complex temp[2][2] = {{0}};
        oq_complex product[2][2] = {{0}};
        for (size_t i = 0; i < 2; i++) {
            for (size_t j = 0; j < 2; j++) {
                for (size_t k = 0; k < 2; k++) {
                    temp[i][j] +=operators[n][i][k] *rho->data[k * 2 + j];
                }
            }
        }
        for (size_t i = 0; i < 2; i++) {
            for (size_t j = 0; j < 2; j++) {
                for (size_t k = 0; k < 2; k++) {
                    product[i][j] +=temp[i][k] *conj(operators[n][j][k]);
                }
            }
        }
        for (size_t i = 0; i < 2; i++) {
            for (size_t j = 0; j < 2; j++) {
                result->data[i * 2 + j] +=product[i][j];
            }
        }
    }
    return result;
}
DensityMatrix *noise_bit_flip(const DensityMatrix *rho, double p){
    if (p < 0.0 || p > 1.0) return NULL;
    const oq_complex operators[2][2][2] = {{{sqrt(1.0 - p), 0},{0, sqrt(1.0 - p)}},{{0, sqrt(p)},{sqrt(p), 0}}};
    return apply_kraus(rho, operators, 2);
}
DensityMatrix *noise_phase_flip(const DensityMatrix *rho, double p){
    if (p < 0.0 || p > 1.0) return NULL;
    const oq_complex operators[2][2][2] = {{{sqrt(1.0 - p), 0},{0, sqrt(1.0 - p)}},{{sqrt(p), 0},{0, -sqrt(p)}}};
    return apply_kraus(rho, operators, 2);
}
DensityMatrix *noise_bit_phase_flip(const DensityMatrix *rho, double p){
    if (p < 0.0 || p > 1.0) return NULL;
    const oq_complex operators[2][2][2] = {{{sqrt(1.0 - p), 0},{0, sqrt(1.0 - p)}},{{0, -I * sqrt(p)},{I * sqrt(p), 0}}};
    return apply_kraus(rho, operators, 2);
}
DensityMatrix *noise_depolarizing(const DensityMatrix *rho, double p){
    if (p < 0.0 || p > 1.0) return NULL;
    double a = sqrt(1.0 - p);
    double b = sqrt(p / 3.0);
    const oq_complex operators[4][2][2] = {
        {
            {a, 0},
            {0, a}
        },
        {
            {0, b},
            {b, 0}
        },
        {
            {0, -I * b},
            {I * b, 0}
        },
        {
            {b, 0},
            {0, -b}
        }
    };
    return apply_kraus(rho, operators, 4);
}
DensityMatrix *noise_amplitude_damping(const DensityMatrix *rho, double gamma){
    if (gamma < 0.0 || gamma > 1.0)return NULL;
    const oq_complex operators[2][2][2] = {
        {
            {1.0, 0},
            {0, sqrt(1.0 - gamma)}
        },
        {
            {0, sqrt(gamma)},
            {0, 0}
        }
    };
    return apply_kraus(rho, operators, 2);
}
DensityMatrix *noise_phase_damping(const DensityMatrix *rho, double gamma){
    if (gamma < 0.0 || gamma > 1.0) return NULL;

    const oq_complex operators[2][2][2] = {
        {
            {1.0, 0},
            {0, sqrt(1.0 - gamma)}
        },
        {
            {0, 0},
            {0, sqrt(gamma)}
        }
    };
    return apply_kraus(rho, operators, 2);
}