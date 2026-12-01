#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(gift64_block_d64_validate_len(1) == GIFT64_BLOCK_D64_OK);
    gift64_key_d64_t key;
    uint8_t mk[8];
    for (size_t i = 0U; i < 8U; ++i) mk[i] = (uint8_t)(i * 11U + 3U);
    gift64_set_key_d64(&key, mk);
    uint8_t pt[8] = {0x10U, 0x32U, 0x54U, 0x76U, 0x98U, 0xbaU, 0xdcU, 0xfeU};
    uint8_t ct[8];
    uint8_t rt[8];
    gift64_encrypt_block_d64(&key, pt, ct);
    gift64_decrypt_block_d64(&key, ct, rt);
    assert(memcmp(pt, rt, 8U) == 0);
    assert(memcmp(pt, ct, 8U) != 0);
    uint8_t src[24];
    uint8_t enc[24];
    uint8_t dec[24];
    for (size_t i = 0U; i < 24U; ++i) src[i] = (uint8_t)(i * 5U + 1U);
    gift64_ctr_crypt_d64(&key, 7ULL, src, enc, 24U);
    gift64_ctr_crypt_d64(&key, 7ULL, enc, dec, 24U);
    assert(memcmp(src, enc, 24U) != 0);
    assert(memcmp(src, dec, 24U) == 0);
    assert(gift64_block_d64_verify_guard(true) == GIFT64_BLOCK_D64_OK);
    return 0;
}
