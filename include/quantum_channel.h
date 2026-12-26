#ifndef OQUBIT_QUANTUM_CHANNEL_H
#define OQUBIT_QUANTUM_CHANNEL_H
#include <stddef.h>
#include <complex.h>
#include "density_matrix.h"
#ifdef __cplusplus
extern "C" {
#endif
typedef struct QuantumChannel {
    size_t dimension;
    size_t kraus_count;
    oq_complex *operators;
} QuantumChannel;
QuantumChannel *quantum_channel_create(size_t dimension,size_t kraus_count,const oq_complex *operators);
QuantumChannel *quantum_channel_identity(size_t dimension);
DensityMatrix *quantum_channel_apply(const QuantumChannel *channel,const DensityMatrix *rho);
QuantumChannel *quantum_channel_compose(const QuantumChannel *after,const QuantumChannel *before);
void quantum_channel_free(QuantumChannel *channel);
#ifdef __cplusplus
}
#endif
#endif