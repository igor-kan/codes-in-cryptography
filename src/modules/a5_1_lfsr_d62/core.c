#include "interface.h"
#include <math.h>
#include <string.h>

static uint32_t a5_1_get(const uint32_t reg, unsigned i) {
    return (reg >> i) & 1U;
}

static uint32_t a5_1_agrees(uint32_t a, uint32_t b, uint32_t c) {
    return (a & b) | (a & c) | (b & c);
}

static void a5_1_step_r1(a5_1_state_d62_t* st) {
    uint32_t fb = a5_1_get(st->r1, 18U) ^ a5_1_get(st->r1, 17U)
                ^ a5_1_get(st->r1, 16U) ^ a5_1_get(st->r1, 13U);
    st->r1 = ((st->r1 >> 1) | (fb << 18)) & 0x7ffffU;
}

static void a5_1_step_r2(a5_1_state_d62_t* st) {
    uint32_t fb = a5_1_get(st->r2, 21U) ^ a5_1_get(st->r2, 20U)
                ^ a5_1_get(st->r2, 16U);
    st->r2 = ((st->r2 >> 1) | (fb << 21)) & 0x3fffffU;
}

static void a5_1_step_r3(a5_1_state_d62_t* st) {
    uint32_t fb = a5_1_get(st->r3, 22U) ^ a5_1_get(st->r3, 21U)
                ^ a5_1_get(st->r3, 20U) ^ a5_1_get(st->r3, 7U);
    st->r3 = ((st->r3 >> 1) | (fb << 22)) & 0x7fffffU;
}

static void a5_1_clock_all(a5_1_state_d62_t* st) {
    a5_1_step_r1(st);
    a5_1_step_r2(st);
    a5_1_step_r3(st);
}

static void a5_1_clock_majority(a5_1_state_d62_t* st) {
    uint32_t m = a5_1_agrees(a5_1_get(st->r1, 8U), a5_1_get(st->r2, 10U), a5_1_get(st->r3, 10U));
    if (a5_1_get(st->r1, 8U) == m) a5_1_step_r1(st);
    if (a5_1_get(st->r2, 10U) == m) a5_1_step_r2(st);
    if (a5_1_get(st->r3, 10U) == m) a5_1_step_r3(st);
}

void a5_1_init_d62(a5_1_state_d62_t* st, uint64_t key, uint32_t frame) {
    if (st == NULL) return;
    st->r1 = 0U;
    st->r2 = 0U;
    st->r3 = 0U;
    for (unsigned i = 0U; i < 64U; ++i) {
        uint32_t b = (uint32_t)((key >> i) & 1ULL);
        st->r1 ^= b << 18;
        st->r2 ^= b << 21;
        st->r3 ^= b << 22;
        a5_1_clock_all(st);
    }
    for (unsigned i = 0U; i < 22U; ++i) {
        uint32_t b = (frame >> i) & 1U;
        st->r1 ^= b << 18;
        st->r2 ^= b << 21;
        st->r3 ^= b << 22;
        a5_1_clock_all(st);
    }
    for (unsigned i = 0U; i < 100U; ++i) {
        a5_1_clock_majority(st);
    }
}

uint8_t a5_1_next_bit_d62(a5_1_state_d62_t* st) {
    if (st == NULL) return 0U;
    a5_1_clock_majority(st);
    uint32_t out = a5_1_get(st->r1, 18U) ^ a5_1_get(st->r2, 21U) ^ a5_1_get(st->r3, 22U);
    return (uint8_t)(out & 1U);
}

void a5_1_keystream_d62(a5_1_state_d62_t* st, uint8_t* out, size_t nbytes) {
    if (st == NULL || out == NULL) return;
    for (size_t i = 0U; i < nbytes; ++i) {
        uint8_t acc = 0U;
        for (unsigned b = 0U; b < 8U; ++b) {
            acc = (uint8_t)((acc << 1) | a5_1_next_bit_d62(st));
        }
        out[i] = acc;
    }
}

void a5_1_encrypt_d62(uint64_t key, uint32_t frame, const uint8_t* in, uint8_t* out, size_t n) {
    if (in == NULL || out == NULL) return;
    a5_1_state_d62_t st;
    a5_1_init_d62(&st, key, frame);
    for (size_t i = 0U; i < n; ++i) {
        uint8_t ks = 0U;
        for (unsigned b = 0U; b < 8U; ++b) {
            ks = (uint8_t)((ks << 1) | a5_1_next_bit_d62(&st));
        }
        out[i] = (uint8_t)(in[i] ^ ks);
    }
}
