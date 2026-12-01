#ifndef ENIGMA_ROTOR_D64_TYPES_H
#define ENIGMA_ROTOR_D64_TYPES_H

#include <stdbool.h>
#include <stddef.h>
#include <stdint.h>

#define ENIGMA_ROTORS_D64 3U
#define ENIGMA_ALPHABET_D64 26U
typedef struct {
    uint8_t wiring[ENIGMA_ROTORS_D64][ENIGMA_ALPHABET_D64];
    uint8_t inv[ENIGMA_ROTORS_D64][ENIGMA_ALPHABET_D64];
    uint8_t notch[ENIGMA_ROTORS_D64];
    uint8_t pos[ENIGMA_ROTORS_D64];
    uint8_t reflector[ENIGMA_ALPHABET_D64];
    uint8_t plug[ENIGMA_ALPHABET_D64];
} enigma_d64_t;

typedef struct {
    uint32_t version;
    uint32_t flags;
} enigma_rotor_d64_meta_t;

#endif /* ENIGMA_ROTOR_D64_TYPES_H */
