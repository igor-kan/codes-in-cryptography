#ifndef RAIL_FENCE_D68_TYPES_H
#define RAIL_FENCE_D68_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define RAIL_FENCE_D68_MAX_TEXT 128U
#define RAIL_FENCE_D68_MAX_RAILS 16U
typedef struct {
    size_t rails;
} rail_fence_d68_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} rail_fence_d68_meta_t;

#endif /* RAIL_FENCE_D68_TYPES_H */
