#ifndef FELDMAN_VSS_D67_TYPES_H
#define FELDMAN_VSS_D67_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define FELDMAN_VSS_D67_MAX_T 8U
#define FELDMAN_VSS_D67_MAX_N 16U
typedef struct {
    uint64_t group_p;
    uint64_t order_q;
    uint64_t g;
    uint32_t t;
    uint32_t n;
} feldman_vss_d67_params_t;
typedef struct {
    uint32_t count;
    uint32_t share[FELDMAN_VSS_D67_MAX_N];
} feldman_vss_d67_shares_t;
typedef struct {
    uint32_t count;
    uint64_t c[FELDMAN_VSS_D67_MAX_T];
} feldman_vss_d67_comms_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} feldman_vss_d67_meta_t;

#endif /* FELDMAN_VSS_D67_TYPES_H */
