#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint16_t shrinking_generator_step16_d66(uint16_t state) {
    uint32_t v = (uint32_t)state << 1;
    if ((v & 0x10000U) != 0U) v ^= SHRINKING_GENERATOR_POLY_A_D66;
    return (uint16_t)(v & 0xffffU);
}

static uint32_t shrinking_generator_step17_d66(uint32_t state) {
    uint32_t v = state << 1;
    if ((v & 0x20000U) != 0U) v ^= SHRINKING_GENERATOR_POLY_B_D66;
    return v & 0x1ffffU;
}

void shrinking_generator_d66_init(shrinking_generator_d66_ctx_t* ctx, const uint8_t key[SHRINKING_GENERATOR_KEY_BYTES_D66]) {
    if (ctx == NULL || key == NULL) return;
    ctx->a = (uint16_t)(((uint16_t)key[0] | ((uint16_t)key[1] << 8)) & 0xffffU);
    ctx->b = ((uint32_t)key[2] | ((uint32_t)key[3] << 8) | ((uint32_t)key[4] << 16)) & 0x1ffffU;
    if (ctx->a == 0U) ctx->a = 1U;
    if (ctx->b == 0U) ctx->b = 1U;
}

static uint8_t shrinking_generator_next_bit_d66(shrinking_generator_d66_ctx_t* ctx) {
    for (;;) {
        ctx->a = shrinking_generator_step16_d66(ctx->a);
        ctx->b = shrinking_generator_step17_d66(ctx->b);
        if (((ctx->a >> 15) & 1U) != 0U) {
            return (uint8_t)((ctx->b >> 16) & 1U);
        }
    }
}

uint8_t shrinking_generator_d66_next_byte(shrinking_generator_d66_ctx_t* ctx) {
    if (ctx == NULL) return 0U;
    uint8_t v = 0U;
    for (unsigned i = 0U; i < 8U; ++i) {
        v = (uint8_t)((v << 1) | shrinking_generator_next_bit_d66(ctx));
    }
    return v;
}

void shrinking_generator_d66_crypt(const uint8_t key[SHRINKING_GENERATOR_KEY_BYTES_D66], const uint8_t* in, uint8_t* out, size_t len) {
    if (key == NULL || in == NULL || out == NULL) return;
    shrinking_generator_d66_ctx_t ctx;
    shrinking_generator_d66_init(&ctx, key);
    for (size_t i = 0U; i < len; ++i) {
        out[i] = (uint8_t)(in[i] ^ shrinking_generator_d66_next_byte(&ctx));
    }
}
