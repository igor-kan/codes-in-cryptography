#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(simeck64_block_d64_validate_len(1) == SIMECK64_BLOCK_D64_OK);
    simeck64_key_d64_t key;
    uint8_t mk[16];
    for (size_t i = 0U; i < 16U; ++i) mk[i] = (uint8_t)(i * 9U + 7U);
    simeck64_set_key_d64(&key, mk);
    uint8_t pt[8] = {0xdeU, 0xadU, 0xbeU, 0xefU, 0x01U, 0x23U, 0x45U, 0x67U};
    uint8_t ct[8];
    uint8_t rt[8];
    simeck64_encrypt_block_d64(&key, pt, ct);
    simeck64_decrypt_block_d64(&key, ct, rt);
    assert(memcmp(pt, rt, 8U) == 0);
    assert(memcmp(pt, ct, 8U) != 0);
    uint8_t src[24];
    uint8_t enc[24];
    uint8_t dec[24];
    for (size_t i = 0U; i < 24U; ++i) src[i] = (uint8_t)(i * 3U + 11U);
    simeck64_ctr_crypt_d64(&key, 9ULL, src, enc, 24U);
    simeck64_ctr_crypt_d64(&key, 9ULL, enc, dec, 24U);
    assert(memcmp(src, enc, 24U) != 0);
    assert(memcmp(src, dec, 24U) == 0);
    assert(simeck64_block_d64_verify_guard(true) == SIMECK64_BLOCK_D64_OK);
    return 0;
}
