#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const char* const enigma_wiring_d64[ENIGMA_ROTORS_D64] = {
    "EKMFLGDQVZNTOWYHXUSPAIBRCJ",
    "AJDKSIRUXBLHWTMCQGZNPYFVOE",
    "BDFHJLCPRTXVZNYEIWGAKMUSQO"
};
static const char* const enigma_notch_d64 = "QEV";
static const char* const enigma_reflector_d64 = "YRUHQSLDPXNGOKMIEBFZCWVJAT";

static uint8_t enigma_forward_d64(const enigma_d64_t* e, unsigned r, uint8_t c) {
    uint8_t idx = (uint8_t)((c + e->pos[r]) % ENIGMA_ALPHABET_D64);
    uint8_t w = e->wiring[r][idx];
    return (uint8_t)((w + ENIGMA_ALPHABET_D64 - e->pos[r]) % ENIGMA_ALPHABET_D64);
}

static uint8_t enigma_backward_d64(const enigma_d64_t* e, unsigned r, uint8_t c) {
    uint8_t idx = (uint8_t)((c + e->pos[r]) % ENIGMA_ALPHABET_D64);
    uint8_t w = e->inv[r][idx];
    return (uint8_t)((w + ENIGMA_ALPHABET_D64 - e->pos[r]) % ENIGMA_ALPHABET_D64);
}

void enigma_init_d64(enigma_d64_t* e, const uint8_t* plug_pairs, size_t pair_count) {
    if (e == NULL) return;
    memset(e, 0, sizeof(*e));
    for (unsigned r = 0U; r < ENIGMA_ROTORS_D64; ++r) {
        e->notch[r] = (uint8_t)(enigma_notch_d64[r] - 'A');
        for (unsigned i = 0U; i < ENIGMA_ALPHABET_D64; ++i) {
            uint8_t w = (uint8_t)(enigma_wiring_d64[r][i] - 'A');
            e->wiring[r][i] = w;
            e->inv[r][w] = (uint8_t)i;
        }
    }
    for (unsigned i = 0U; i < ENIGMA_ALPHABET_D64; ++i) {
        e->reflector[i] = (uint8_t)(enigma_reflector_d64[i] - 'A');
        e->plug[i] = (uint8_t)i;
    }
    if (plug_pairs != NULL) {
        for (size_t p = 0U; p < pair_count; ++p) {
            uint8_t a = plug_pairs[2U * p];
            uint8_t b = plug_pairs[2U * p + 1U];
            if (a < ENIGMA_ALPHABET_D64 && b < ENIGMA_ALPHABET_D64) {
                e->plug[a] = b;
                e->plug[b] = a;
            }
        }
    }
}

void enigma_reset_d64(enigma_d64_t* e, uint8_t a, uint8_t b, uint8_t c) {
    if (e == NULL) return;
    e->pos[0] = (uint8_t)(a % ENIGMA_ALPHABET_D64);
    e->pos[1] = (uint8_t)(b % ENIGMA_ALPHABET_D64);
    e->pos[2] = (uint8_t)(c % ENIGMA_ALPHABET_D64);
}

void enigma_step_d64(enigma_d64_t* e) {
    if (e == NULL) return;
    bool mid_notch = (e->pos[1] == e->notch[1]);
    bool right_notch = (e->pos[0] == e->notch[0]);
    if (mid_notch) {
        e->pos[2] = (uint8_t)((e->pos[2] + 1U) % ENIGMA_ALPHABET_D64);
        e->pos[1] = (uint8_t)((e->pos[1] + 1U) % ENIGMA_ALPHABET_D64);
    } else if (right_notch) {
        e->pos[1] = (uint8_t)((e->pos[1] + 1U) % ENIGMA_ALPHABET_D64);
    }
    e->pos[0] = (uint8_t)((e->pos[0] + 1U) % ENIGMA_ALPHABET_D64);
}

int enigma_encrypt_char_d64(enigma_d64_t* e, int ch) {
    if (e == NULL) return ch;
    if (ch < 'A' || ch > 'Z') return ch;
    enigma_step_d64(e);
    uint8_t c = (uint8_t)(ch - 'A');
    c = e->plug[c];
    c = enigma_forward_d64(e, 0U, c);
    c = enigma_forward_d64(e, 1U, c);
    c = enigma_forward_d64(e, 2U, c);
    c = e->reflector[c];
    c = enigma_backward_d64(e, 2U, c);
    c = enigma_backward_d64(e, 1U, c);
    c = enigma_backward_d64(e, 0U, c);
    c = e->plug[c];
    return (int)('A' + c);
}

void enigma_encrypt_text_d64(enigma_d64_t* e, const char* in, char* out, size_t len) {
    if (e == NULL || in == NULL || out == NULL) return;
    for (size_t i = 0U; i < len; ++i) out[i] = (char)enigma_encrypt_char_d64(e, (int)(unsigned char)in[i]);
}
