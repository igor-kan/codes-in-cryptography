#ifndef HOMOPHONIC_SUBSTITUTION_D72_TYPES_H
#define HOMOPHONIC_SUBSTITUTION_D72_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define HOMOPHONIC_SUBSTITUTION_D72_MAX_TEXT 64U
#define HOMOPHONIC_SUBSTITUTION_D72_MAX_ENC 128U
#define HOMOPHONIC_SUBSTITUTION_D72_MAX_KEY 32U
typedef struct {
    uint8_t letters[26];
    uint8_t codes[26][3];
    int8_t lookup[100];
    uint8_t ready;
} homophonic_substitution_d72_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} homophonic_substitution_d72_meta_t;

#endif /* HOMOPHONIC_SUBSTITUTION_D72_TYPES_H */
