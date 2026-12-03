#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(midori64_block_d65_validate_len(1) == MIDORI64_BLOCK_D65_OK);
    midori64_key_d65_t key;
    uint8_t mk[16] = {0x00U,0x11U,0x22U,0x33U,0x44U,0x55U,0x66U,0x77U,0x88U,0x99U,0xaaU,0xbbU,0xccU,0xddU,0xeeU,0xffU};
    uint8_t pt[8] = {0x01U,0x23U,0x45U,0x67U,0x89U,0xabU,0xcdU,0xefU};
    uint8_t ct[8];
    uint8_t rt[8];
    midori64_set_key_d65(&key, mk);
    midori64_encrypt_block_d65(&key, pt, ct);
    midori64_decrypt_block_d65(&key, ct, rt);
    assert(memcmp(pt, rt, 8U) == 0);
    assert(memcmp(pt, ct, 8U) != 0);
    uint8_t other[16];
    for (size_t i = 0U; i < 16U; ++i) other[i] = (uint8_t)(mk[i] ^ 0x5aU);
    midori64_key_d65_t key2;
    uint8_t ct2[8];
    midori64_set_key_d65(&key2, other);
    midori64_encrypt_block_d65(&key2, pt, ct2);
    assert(memcmp(ct, ct2, 8U) != 0);
    assert(midori64_block_d65_verify_guard(true) == MIDORI64_BLOCK_D65_OK);
    return 0;
}
