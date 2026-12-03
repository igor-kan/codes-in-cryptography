#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(rsa_oaep_d65_validate_len(1) == RSA_OAEP_D65_OK);
    rsa_oaep_d65_t key;
    uint8_t msg[2] = {0x41U,0x5aU};
    uint8_t seed[2] = {0x01U,0x02U};
    uint8_t ct[8];
    uint8_t pt[8];
    size_t ptlen = 0U;
    assert(rsa_oaep_d65_init(&key, 2147483647ULL, 2147483629ULL, 65537ULL) == RSA_OAEP_D65_OK);
    assert(key.k == 8U);
    assert(rsa_oaep_d65_encrypt(&key, msg, 2U, seed, ct, sizeof(ct)) == RSA_OAEP_D65_OK);
    assert(rsa_oaep_d65_decrypt(&key, ct, sizeof(ct), pt, sizeof(pt), &ptlen) == RSA_OAEP_D65_OK);
    assert(ptlen == 2U);
    assert(memcmp(msg, pt, 2U) == 0);
    uint8_t bad[8];
    memcpy(bad, ct, 8U);
    bad[3] ^= 0x40U;
    ptlen = 0U;
    assert(rsa_oaep_d65_decrypt(&key, bad, sizeof(bad), pt, sizeof(pt), &ptlen) != RSA_OAEP_D65_OK);
    assert(rsa_oaep_d65_verify_guard(true) == RSA_OAEP_D65_OK);
    return 0;
}
