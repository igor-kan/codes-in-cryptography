#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(sm4_block_d65_validate_len(1) == SM4_BLOCK_D65_OK);
    sm4_key_d65_t key;
    uint8_t mk[16] = {0x01U,0x23U,0x45U,0x67U,0x89U,0xabU,0xcdU,0xefU,0xfeU,0xdcU,0xbaU,0x98U,0x76U,0x54U,0x32U,0x10U};
    uint8_t pt[16] = {0x01U,0x23U,0x45U,0x67U,0x89U,0xabU,0xcdU,0xefU,0xfeU,0xdcU,0xbaU,0x98U,0x76U,0x54U,0x32U,0x10U};
    uint8_t expect[16] = {0x68U,0x1eU,0xdfU,0x34U,0xd2U,0x06U,0x96U,0x5eU,0x86U,0xb3U,0xe9U,0x4fU,0x53U,0x6eU,0x42U,0x46U};
    uint8_t ct[16];
    uint8_t rt[16];
    sm4_set_key_d65(&key, mk);
    sm4_encrypt_block_d65(&key, pt, ct);
    assert(memcmp(ct, expect, 16U) == 0);
    sm4_decrypt_block_d65(&key, ct, rt);
    assert(memcmp(pt, rt, 16U) == 0);
    uint8_t nonce[8] = {0x00U,0x01U,0x02U,0x03U,0x04U,0x05U,0x06U,0x07U};
    uint8_t src[37];
    uint8_t enc[37];
    uint8_t dec[37];
    for (size_t i = 0U; i < 37U; ++i) src[i] = (uint8_t)(i * 13U + 5U);
    sm4_ctr_crypt_d65(&key, nonce, src, enc, 37U);
    sm4_ctr_crypt_d65(&key, nonce, enc, dec, 37U);
    assert(memcmp(src, enc, 37U) != 0);
    assert(memcmp(src, dec, 37U) == 0);
    assert(sm4_block_d65_verify_guard(true) == SM4_BLOCK_D65_OK);
    return 0;
}
