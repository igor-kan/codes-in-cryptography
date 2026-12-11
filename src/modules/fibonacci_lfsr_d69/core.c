#include "interface.h"
#include <math.h>
#include <string.h>

static uint8_t fibonacci_lfsr_step_d69(uint16_t* state, uint16_t taps) {
    uint16_t fb = (uint16_t)(*state & taps);
    uint8_t bit = 0U;
    while (fb != 0U) {
        bit = (uint8_t)(bit ^ (uint8_t)(fb & 1U));
        fb = (uint16_t)(fb >> 1);
    }
    uint8_t out = (uint8_t)((*state >> 15) & 1U);
    *state = (uint16_t)(((*state << 1) | (uint16_t)bit) & 0xFFFFU);
    return out;
}

static uint8_t fibonacci_lfsr_byte_d69(uint16_t* state, uint16_t taps) {
    uint8_t b = 0U;
    for (uint32_t i = 0U; i < 8U; ++i) {
        b = (uint8_t)((uint8_t)(b << 1) | fibonacci_lfsr_step_d69(state, taps));
    }
    return b;
}

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_init(fibonacci_lfsr_d69_t* ctx, uint16_t seed, uint16_t taps) {
    if (ctx == NULL) return FIBONACCI_LFSR_D69_ERR_NULL;
    if (seed == 0U || taps == 0U) return FIBONACCI_LFSR_D69_ERR_INVALID;
    ctx->state = seed;
    ctx->taps = taps;
    return FIBONACCI_LFSR_D69_OK;
}

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_stream(const fibonacci_lfsr_d69_t* ctx, size_t len, uint8_t* out) {
    if (ctx == NULL || out == NULL) return FIBONACCI_LFSR_D69_ERR_NULL;
    if (len > FIBONACCI_LFSR_D69_MAX_BYTES) return FIBONACCI_LFSR_D69_ERR_BOUNDS;
    if (ctx->state == 0U || ctx->taps == 0U) return FIBONACCI_LFSR_D69_ERR_INVALID;
    uint16_t state = ctx->state;
    uint16_t mask = ctx->taps;
    for (size_t i = 0U; i < len; ++i) out[i] = fibonacci_lfsr_byte_d69(&state, mask);
    return FIBONACCI_LFSR_D69_OK;
}

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_crypt(fibonacci_lfsr_d69_t* ctx, const uint8_t* in, size_t len, uint8_t* out) {
    if (ctx == NULL || out == NULL) return FIBONACCI_LFSR_D69_ERR_NULL;
    if (in == NULL && len != 0U) return FIBONACCI_LFSR_D69_ERR_NULL;
    if (len > FIBONACCI_LFSR_D69_MAX_BYTES) return FIBONACCI_LFSR_D69_ERR_BOUNDS;
    if (ctx->state == 0U || ctx->taps == 0U) return FIBONACCI_LFSR_D69_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        out[i] = (uint8_t)(in[i] ^ fibonacci_lfsr_byte_d69(&ctx->state, ctx->taps));
    }
    return FIBONACCI_LFSR_D69_OK;
}
