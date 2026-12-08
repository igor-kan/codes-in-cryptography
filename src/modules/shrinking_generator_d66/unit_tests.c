#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(shrinking_generator_d66_validate_len(1) == SHRINKING_GENERATOR_D66_OK);
    shrinking_generator_d66_ctx_t ctx;
    uint8_t key[8] = {0x21U,0x43U,0x65U,0x87U,0xa9U,0x00U,0x00U,0x00U};
    shrinking_generator_d66_init(&ctx, key);
    uint8_t ks[8];
    for (size_t i = 0U; i < 8U; ++i) ks[i] = shrinking_generator_d66_next_byte(&ctx);
    const uint8_t expect[8] = {0xf2U,0xddU,0xeaU,0x60U,0xd9U,0xa0U,0x83U,0x69U};
    assert(memcmp(ks, expect, 8U) == 0);
    uint8_t src[24];
    uint8_t enc[24];
    uint8_t dec[24];
    for (size_t i = 0U; i < 24U; ++i) src[i] = (uint8_t)(i * 31U + 7U);
    shrinking_generator_d66_crypt(key, src, enc, 24U);
    shrinking_generator_d66_crypt(key, enc, dec, 24U);
    assert(memcmp(src, dec, 24U) == 0);
    assert(memcmp(src, enc, 24U) != 0);
    uint8_t key2[8] = {0x21U,0x43U,0x65U,0x87U,0xaaU,0x00U,0x00U,0x00U};
    uint8_t enc2[24];
    shrinking_generator_d66_crypt(key2, src, enc2, 24U);
    assert(memcmp(enc, enc2, 24U) != 0);
    assert(shrinking_generator_d66_verify_guard(true) == SHRINKING_GENERATOR_D66_OK);
    return 0;
}
