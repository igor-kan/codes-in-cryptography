#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(gost28147_feistel_d63_validate_len(1) == GOST28147_FEISTEL_D63_OK);
    gost28147_key_d63_t key;
    uint8_t raw[32];
    for (size_t i = 0U; i < 32U; ++i) raw[i] = (uint8_t)(i * 7U + 1U);
    gost28147_set_key_d63(&key, raw);
    uint8_t pt[8] = {0x01U, 0x23U, 0x45U, 0x67U, 0x89U, 0xabU, 0xcdU, 0xefU};
    uint8_t ct[8];
    uint8_t rt[8];
    gost28147_encrypt_block_d63(&key, pt, ct);
    assert(memcmp(pt, ct, 8U) != 0);
    gost28147_decrypt_block_d63(&key, ct, rt);
    assert(memcmp(pt, rt, 8U) == 0);
    uint8_t alt[8];
    memcpy(alt, pt, 8U);
    alt[0] ^= 0x01U;
    uint8_t ct2[8];
    gost28147_encrypt_block_d63(&key, alt, ct2);
    assert(memcmp(ct, ct2, 8U) != 0);
    uint8_t src[40];
    uint8_t enc[40];
    uint8_t dec[40];
    for (size_t i = 0U; i < 40U; ++i) src[i] = (uint8_t)(i * 3U + 5U);
    gost28147_ctr_crypt_d63(&key, 0x1122334455667788ULL, src, enc, 40U);
    assert(memcmp(src, enc, 40U) != 0);
    gost28147_ctr_crypt_d63(&key, 0x1122334455667788ULL, enc, dec, 40U);
    assert(memcmp(src, dec, 40U) == 0);
    uint8_t cblock[8];
    for (size_t i = 0U; i < 8U; ++i) cblock[i] = (uint8_t)((0x1122334455667788ULL >> (8U * i)) & 0xffU);
    uint8_t ks[8];
    gost28147_encrypt_block_d63(&key, cblock, ks);
    for (size_t i = 0U; i < 8U; ++i) assert(enc[i] == (uint8_t)(src[i] ^ ks[i]));
    uint8_t enc2[40];
    gost28147_ctr_crypt_d63(&key, 0x1122334455667789ULL, src, enc2, 40U);
    assert(memcmp(enc, enc2, 40U) != 0);
    assert(gost28147_feistel_d63_verify_guard(true) == GOST28147_FEISTEL_D63_OK);
    return 0;
}
