#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(rectangle_block_d65_validate_len(1) == RECTANGLE_BLOCK_D65_OK);
    rectangle_key_d65_t key;
    uint8_t mk[10] = {0x00U,0x11U,0x22U,0x33U,0x44U,0x55U,0x66U,0x77U,0x88U,0x99U};
    uint8_t pt[8] = {0x01U,0x23U,0x45U,0x67U,0x89U,0xabU,0xcdU,0xefU};
    uint8_t ct[8];
    uint8_t rt[8];
    rectangle_set_key_d65(&key, mk);
    rectangle_encrypt_block_d65(&key, pt, ct);
    rectangle_decrypt_block_d65(&key, ct, rt);
    assert(memcmp(pt, rt, 8U) == 0);
    assert(memcmp(pt, ct, 8U) != 0);
    uint8_t other_key[10] = {0xffU,0xeeU,0xddU,0xccU,0xbbU,0xaaU,0x99U,0x88U,0x77U,0x66U};
    rectangle_key_d65_t key2;
    uint8_t ct2[8];
    rectangle_set_key_d65(&key2, other_key);
    rectangle_encrypt_block_d65(&key2, pt, ct2);
    assert(memcmp(ct, ct2, 8U) != 0);
    assert(rectangle_block_d65_verify_guard(true) == RECTANGLE_BLOCK_D65_OK);
    return 0;
}
