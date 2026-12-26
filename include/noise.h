#ifndef OQUBIT_NOISE_H
#define OQUBIT_NOISE_H
#include "density_matrix.h"
#ifdef __cplusplus
extern "C" {
#endif
DensityMatrix *noise_bit_flip(const DensityMatrix *rho, double p);
DensityMatrix *noise_phase_flip(const DensityMatrix *rho, double p);
DensityMatrix *noise_bit_phase_flip(const DensityMatrix *rho, double p);
DensityMatrix *noise_depolarizing(const DensityMatrix *rho, double p);
DensityMatrix *noise_amplitude_damping(const DensityMatrix *rho, double gamma);
DensityMatrix *noise_phase_damping(const DensityMatrix *rho, double gamma);
#ifdef __cplusplus
}
#endif
#endif