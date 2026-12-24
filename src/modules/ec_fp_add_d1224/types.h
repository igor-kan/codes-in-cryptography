#ifndef EC_FP_ADD_D1224_TYPES_H
#define EC_FP_ADD_D1224_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

typedef struct {
    uint64_t x;
    uint64_t y;
    bool inf;
} ec_pt_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} ec_fp_add_d1224_meta_t;

#endif /* EC_FP_ADD_D1224_TYPES_H */
