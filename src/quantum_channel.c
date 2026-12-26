#include <stdlib.h>
#include <stdint.h>
#include <math.h>
#include <complex.h>
#include "quantum_channel.h"
#define QC_TOLERANCE 1e-10
static int valid_size(size_t dimension, size_t count){
    if (dimension == 0 || count == 0) return 0;
    if (dimension > SIZE_MAX / dimension) return 0;
    size_t matrix_size = dimension * dimension;
    if (count > SIZE_MAX / matrix_size) return 0;
    return 1;
}
static int validate_operators(size_t dimension,size_t count,const oq_complex *operators){
    for (size_t i = 0; i < dimension; i++) {
        for (size_t j = 0; j < dimension; j++) {
            oq_complex sum = 0.0;
            for (size_t n = 0; n < count; n++) {
                const oq_complex *K = operators + n * dimension * dimension;
                for (size_t k = 0; k < dimension; k++) {
                    sum += conj(K[k * dimension + i]) *K[k * dimension + j];
                }
            }
            oq_complex expected = (i == j) ? 1.0 : 0.0;
            if (!isfinite(creal(sum)) ||!isfinite(cimag(sum)) ||cabs(sum - expected) > QC_TOLERANCE) return 0;
        }
    }
    return 1;
}
QuantumChannel *quantum_channel_create(size_t dimension,size_t kraus_count,const oq_complex *operators){
    if (!operators ||!valid_size(dimension, kraus_count)) return NULL;
    if (!validate_operators(dimension, kraus_count, operators)) return NULL;
    size_t total = kraus_count * dimension * dimension;
    QuantumChannel *channel = malloc(sizeof(QuantumChannel));
    if (!channel) return NULL;
    channel->operators = malloc(total * sizeof(oq_complex));
    if (!channel->operators) {
        free(channel);
        return NULL;
    }
    for (size_t i = 0; i < total; i++) {
        channel->operators[i] = operators[i];
    }
    channel->dimension = dimension;
    channel->kraus_count = kraus_count;
    return channel;
}
QuantumChannel *quantum_channel_identity(size_t dimension){
    if (dimension == 0 || dimension > SIZE_MAX / dimension) return NULL;
    size_t matrix_size = dimension * dimension;
    oq_complex *identity = calloc(matrix_size, sizeof(oq_complex));
    if (!identity) return NULL;
    for (size_t i = 0; i < dimension; i++) {
        identity[i * dimension + i] = 1.0;
    }
    QuantumChannel *channel = quantum_channel_create( dimension, 1, identity);
    free(identity);
    return channel;
}
DensityMatrix *quantum_channel_apply(const QuantumChannel *channel,const DensityMatrix *rho){
    if (!channel || !rho ||!channel->operators || !rho->data ||channel->dimension != rho->dimension ||!valid_size(channel->dimension, channel->kraus_count)) return NULL;
    size_t d = channel->dimension;
    if (d > SIZE_MAX / d ||d * d > SIZE_MAX / sizeof(oq_complex))return NULL;
    size_t matrix_size = d * d;
    oq_complex *temp = malloc(matrix_size * sizeof(oq_complex));
    if (!temp) return NULL;
    DensityMatrix *result = density_matrix_create(d);
    if (!result) {
        free(temp);
        return NULL;
    }
    for (size_t n = 0; n < channel->kraus_count; n++) {
        const oq_complex *K = channel->operators + n * matrix_size;
        for (size_t i = 0; i < d; i++) {
            for (size_t j = 0; j < d; j++) {
                oq_complex sum = 0.0;
                for (size_t k = 0; k < d; k++) {
                    sum += K[i * d + k] *density_matrix_get(rho, k, j);
                }
                temp[i * d + j] = sum;
            }
        }
        for (size_t i = 0; i < d; i++) {
            for (size_t j = 0; j < d; j++) {
                oq_complex sum = 0.0;
                for (size_t k = 0; k < d; k++) {
                    sum += temp[i * d + k] * conj(K[j * d + k]);
                }
                oq_complex current = density_matrix_get(result, i, j);
                density_matrix_set(result, i, j, current + sum);
            }
        }
    }
    free(temp);
    return result;
}
QuantumChannel *quantum_channel_compose(const QuantumChannel *after,const QuantumChannel *before){
    if (!after || !before ||!after->operators || !before->operators ||after->dimension != before->dimension ||!valid_size(after->dimension, after->kraus_count) ||!valid_size(before->dimension, before->kraus_count)) return NULL;
    size_t d = after->dimension;
    if (after->kraus_count >SIZE_MAX / before->kraus_count) return NULL;
    size_t count = after->kraus_count * before->kraus_count;
    if (!valid_size(d, count)) return NULL;
    size_t matrix_size = d * d;
    oq_complex *operators = calloc(count * matrix_size, sizeof(oq_complex));
    if (!operators) return NULL;
    size_t index = 0;
    for (size_t i = 0; i < after->kraus_count; i++) {
        const oq_complex *A = after->operators + i * matrix_size;
        for (size_t j = 0; j < before->kraus_count; j++) {
            const oq_complex *B = before->operators + j * matrix_size;
            oq_complex *C = operators + index * matrix_size;
            for (size_t row = 0; row < d; row++) {
                for (size_t col = 0; col < d; col++) {
                    oq_complex sum = 0.0;
                    for (size_t k = 0; k < d; k++) {
                        sum += A[row * d + k] * B[k * d + col];
                    }
                    C[row * d + col] = sum;
                }
            }
            index++;
        }
    }
    QuantumChannel *composed = quantum_channel_create(d, count, operators);
    free(operators);
    return composed;
}
void quantum_channel_free(QuantumChannel *channel){
    if (!channel) return;
    free(channel->operators);
    free(channel);
}
