#ifndef CHAOCIPHER_D73_TYPES_H
#define CHAOCIPHER_D73_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define CHAOCIPHER_D73_MAX_TEXT 128U
#define CHAOCIPHER_D73_MAX_KEY 64U
typedef struct {
    uint8_t left[26];
    uint8_t right[26];
    uint8_t ready;
} chaocipher_d73_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} chaocipher_d73_meta_t;

#endif /* CHAOCIPHER_D73_TYPES_H */
