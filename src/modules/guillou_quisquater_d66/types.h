#ifndef GUILLOU_QUISQUATER_D66_TYPES_H
#define GUILLOU_QUISQUATER_D66_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define GUILLOU_QUISQUATER_HASH_INIT_D66 2166136261U
#define GUILLOU_QUISQUATER_HASH_PRIME_D66 16777619U
typedef struct {
    uint64_t n;
    uint64_t e;
    uint64_t v;
    uint64_t s;
    size_t k;
} guillou_quisquater_d66_key_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} guillou_quisquater_d66_meta_t;

#endif /* GUILLOU_QUISQUATER_D66_TYPES_H */
