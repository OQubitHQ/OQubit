#include <stdlib.h>
#include <stdint.h>
#include <complex.h>
#include "partial_trace.h"
static int allocation_size_valid(size_t count, size_t element_size){
    return element_size != 0 && count <= SIZE_MAX / element_size;
}
static int calculate_total_dimension(const size_t *dimensions,size_t count,size_t *total){
    if (!dimensions || !total || count == 0) return 0;
    size_t result = 1;
    for (size_t i = 0; i < count; i++) {
        if (dimensions[i] == 0) return 0;
        if (result > SIZE_MAX / dimensions[i]) return 0;
        result *= dimensions[i];
    }
    *total = result;
    return 1;
}
static void decode_index(size_t index,const size_t *dimensions,size_t count,size_t *coordinates){
    for (size_t i = count; i-- > 0;) {
        coordinates[i] = index % dimensions[i];
        index /= dimensions[i];
    }
}
static size_t encode_selected_index(const size_t *coordinates,const size_t *dimensions,const size_t *keep,size_t keep_count){
    size_t index = 0;
    for (size_t i = 0; i < keep_count; i++) {
        size_t subsystem = keep[i];
        index = index * dimensions[subsystem] + coordinates[subsystem];
    }
    return index;
}
static int validate_keep_indices(const size_t *keep,size_t keep_count,size_t subsystem_count){
    for (size_t i = 0; i < keep_count; i++) {
        if (keep[i] >= subsystem_count)
            return 0;
        for (size_t j = 0; j < i; j++) {
            if (keep[i] == keep[j])
                return 0;
        }
    }
    return 1;
}
static int is_retained(size_t subsystem,const size_t *keep,size_t keep_count){
    for (size_t i = 0; i < keep_count; i++) {
        if (keep[i] == subsystem)
            return 1;
    }
    return 0;
}
DensityMatrix *partial_trace(const DensityMatrix *rho,const size_t *subsystem_dimensions,size_t subsystem_count,const size_t *keep,size_t keep_count){
    if (!rho ||!rho->data ||!subsystem_dimensions ||!keep ||subsystem_count == 0 ||keep_count == 0 ||keep_count > subsystem_count) return NULL;
    if (!allocation_size_valid(subsystem_count, sizeof(size_t)) ||!allocation_size_valid(keep_count, sizeof(size_t))) return NULL;
    size_t full_dimension = 0;
    if (!calculate_total_dimension(subsystem_dimensions,subsystem_count,&full_dimension)) return NULL;
    if (rho->dimension != full_dimension) return NULL;
    if (!validate_keep_indices(keep,keep_count,subsystem_count))return NULL;
    size_t reduced_dimension = 1;
    for (size_t i = 0; i < keep_count; i++) {
        size_t d = subsystem_dimensions[keep[i]];
        if (reduced_dimension > SIZE_MAX / d)
            return NULL;
        reduced_dimension *= d;
    }
    if (reduced_dimension >SIZE_MAX / reduced_dimension)return NULL;
    size_t reduced_matrix_size =reduced_dimension * reduced_dimension;
    if (!allocation_size_valid(reduced_matrix_size,sizeof(oq_complex)))
        return NULL;
    size_t *row_coordinates = malloc(subsystem_count * sizeof(size_t));
    size_t *col_coordinates = malloc(subsystem_count * sizeof(size_t));
    if (!row_coordinates || !col_coordinates) {
        free(row_coordinates);
        free(col_coordinates);
        return NULL;
    }
    DensityMatrix *result = density_matrix_create(reduced_dimension);
    if (!result) {
        free(row_coordinates);
        free(col_coordinates);
        return NULL;
    }
    for (size_t i = 0; i < full_dimension; i++) {
       decode_index(i,subsystem_dimensions,subsystem_count,row_coordinates);
        for (size_t j = 0; j < full_dimension; j++) {
            decode_index(j,subsystem_dimensions,subsystem_count,col_coordinates);
            int valid = 1;
            for (size_t s = 0; s < subsystem_count; s++) {
                if (!is_retained(s, keep, keep_count)) {
                    if (row_coordinates[s] !=col_coordinates[s]) {
                        valid = 0;
                        break;
                    }
                }
            }
            if (!valid) continue;
            size_t reduced_row = encode_selected_index(row_coordinates,subsystem_dimensions,keep,keep_count);
            size_t reduced_col = encode_selected_index(col_coordinates,subsystem_dimensions,keep,keep_count);
            oq_complex current = density_matrix_get(result,reduced_row,reduced_col);
            oq_complex value = density_matrix_get(rho, i, j);
            density_matrix_set(result,reduced_row,reduced_col,current + value);
        }
    }
    free(row_coordinates);
    free(col_coordinates);
    return result;
}