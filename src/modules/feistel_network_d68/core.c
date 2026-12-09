#include "interface.h"
#include <math.h>
#include <string.h>

static uint32_t feistel_round_d68(uint32_t r, uint32_t half, uint32_t key) {
    uint32_t v = half ^ (key + 0x9e3779b9U * (r + 1U));
    v ^= v >> 13;
    v *= 0x85ebca6bU;
    v ^= v >> 16;
    v += 0x7f4a7c15U;
    return v;
}

feistel_network_d68_err_t feistel_network_d68_init(feistel_network_d68_t* ctx, const uint32_t* key, uint32_t rounds) {
    if (ctx == NULL || key == NULL) return FEISTEL_NETWORK_D68_ERR_NULL;
    if (rounds < 1U || rounds > FEISTEL_NETWORK_D68_ROUNDS) return FEISTEL_NETWORK_D68_ERR_BOUNDS;
    ctx->rounds = rounds;
    for (uint32_t i = 0U; i < rounds; ++i) ctx->key[i] = key[i];
    for (uint32_t i = rounds; i < FEISTEL_NETWORK_D68_ROUNDS; ++i) ctx->key[i] = 0U;
    return FEISTEL_NETWORK_D68_OK;
}

feistel_network_d68_err_t feistel_network_d68_encrypt(const feistel_network_d68_t* ctx, uint64_t block, uint64_t* out) {
    if (ctx == NULL || out == NULL) return FEISTEL_NETWORK_D68_ERR_NULL;
    if (ctx->rounds < 1U || ctx->rounds > FEISTEL_NETWORK_D68_ROUNDS) return FEISTEL_NETWORK_D68_ERR_INVALID;
    uint32_t left = (uint32_t)(block >> 32);
    uint32_t right = (uint32_t)(block & 0xffffffffULL);
    for (uint32_t r = 0U; r < ctx->rounds; ++r) {
        uint32_t next_left = right;
        uint32_t next_right = left ^ feistel_round_d68(r, right, ctx->key[r]);
        left = next_left;
        right = next_right;
    }
    *out = ((uint64_t)left << 32) | (uint64_t)right;
    return FEISTEL_NETWORK_D68_OK;
}

feistel_network_d68_err_t feistel_network_d68_decrypt(const feistel_network_d68_t* ctx, uint64_t block, uint64_t* out) {
    if (ctx == NULL || out == NULL) return FEISTEL_NETWORK_D68_ERR_NULL;
    if (ctx->rounds < 1U || ctx->rounds > FEISTEL_NETWORK_D68_ROUNDS) return FEISTEL_NETWORK_D68_ERR_INVALID;
    uint32_t left = (uint32_t)(block >> 32);
    uint32_t right = (uint32_t)(block & 0xffffffffULL);
    for (uint32_t r = ctx->rounds; r > 0U; --r) {
        uint32_t prev_right = left;
        uint32_t prev_left = right ^ feistel_round_d68(r - 1U, prev_right, ctx->key[r - 1U]);
        left = prev_left;
        right = prev_right;
    }
    *out = ((uint64_t)left << 32) | (uint64_t)right;
    return FEISTEL_NETWORK_D68_OK;
}
