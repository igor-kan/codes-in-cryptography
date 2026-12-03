#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(winternitz_ots_d65_validate_len(1) == WINTERNITZ_OTS_D65_OK);
    wots_key_d65_t key;
    wots_sig_d65_t sig;
    uint8_t seed[32];
    for (size_t i = 0U; i < 32U; ++i) seed[i] = (uint8_t)(i * 7U + 1U);
    wots_keygen_d65(&key, seed);
    const char* msg = "winternitz";
    wots_sign_d65(&key, (const uint8_t*)msg, 10U, sig);
    assert(wots_verify_d65(&key, (const uint8_t*)msg, 10U, sig) == 1);
    wots_sig_d65_t bad;
    memcpy(bad, sig, sizeof(bad));
    bad[0][0] ^= 0x01U;
    assert(wots_verify_d65(&key, (const uint8_t*)msg, 10U, bad) == 0);
    assert(wots_verify_d65(&key, (const uint8_t*)"winternitx", 10U, sig) == 0);
    wots_key_d65_t key2;
    wots_keygen_d65(&key2, seed);
    assert(memcmp(key.pk, key2.pk, sizeof(key.pk)) == 0);
    assert(winternitz_ots_d65_verify_guard(true) == WINTERNITZ_OTS_D65_OK);
    return 0;
}
