#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(fibonacci_lfsr_d69_validate_len(1) == FIBONACCI_LFSR_D69_OK);
    fibonacci_lfsr_d69_t ctx;
    assert(fibonacci_lfsr_d69_init(&ctx, 0xACE1U, 0xB400U) == FIBONACCI_LFSR_D69_OK);
    uint8_t ks1[16];
    uint8_t ks2[16];
    assert(fibonacci_lfsr_d69_stream(&ctx, 16U, ks1) == FIBONACCI_LFSR_D69_OK);
    fibonacci_lfsr_d69_t same;
    assert(fibonacci_lfsr_d69_init(&same, 0xACE1U, 0xB400U) == FIBONACCI_LFSR_D69_OK);
    assert(fibonacci_lfsr_d69_stream(&same, 16U, ks2) == FIBONACCI_LFSR_D69_OK);
    assert(memcmp(ks1, ks2, 16U) == 0);
    uint8_t pt[16];
    uint8_t ct[16];
    uint8_t rt[16];
    for (size_t i = 0U; i < 16U; ++i) pt[i] = (uint8_t)(i * 37U + 5U);
    fibonacci_lfsr_d69_t enc;
    assert(fibonacci_lfsr_d69_init(&enc, 0xACE1U, 0xB400U) == FIBONACCI_LFSR_D69_OK);
    assert(fibonacci_lfsr_d69_crypt(&enc, pt, 16U, ct) == FIBONACCI_LFSR_D69_OK);
    for (size_t i = 0U; i < 16U; ++i) assert(ct[i] == (uint8_t)(pt[i] ^ ks1[i]));
    fibonacci_lfsr_d69_t dec;
    assert(fibonacci_lfsr_d69_init(&dec, 0xACE1U, 0xB400U) == FIBONACCI_LFSR_D69_OK);
    assert(fibonacci_lfsr_d69_crypt(&dec, ct, 16U, rt) == FIBONACCI_LFSR_D69_OK);
    assert(memcmp(pt, rt, 16U) == 0);
    fibonacci_lfsr_d69_t other;
    assert(fibonacci_lfsr_d69_init(&other, 0x1234U, 0xB400U) == FIBONACCI_LFSR_D69_OK);
    uint8_t ks3[16];
    assert(fibonacci_lfsr_d69_stream(&other, 16U, ks3) == FIBONACCI_LFSR_D69_OK);
    assert(memcmp(ks1, ks3, 16U) != 0);
    assert(fibonacci_lfsr_d69_init(&ctx, 0U, 0xB400U) == FIBONACCI_LFSR_D69_ERR_INVALID);
    assert(fibonacci_lfsr_d69_init(&ctx, 0xACE1U, 0U) == FIBONACCI_LFSR_D69_ERR_INVALID);
    assert(fibonacci_lfsr_d69_verify_guard(true) == FIBONACCI_LFSR_D69_OK);
    return 0;
}
