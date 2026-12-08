#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(lwe_regev_d67_validate_len(1) == LWE_REGEV_D67_OK);
    lwe_regev_d67_key_t key;
    assert(lwe_regev_d67_init(&key, 4093U, 12345ULL) == LWE_REGEV_D67_OK);
    assert(key.q == 4093U);
    uint32_t ct[LWE_REGEV_D67_N + 1U];
    uint32_t ct2[LWE_REGEV_D67_N + 1U];
    uint8_t bit = 255U;
    assert(lwe_regev_d67_encrypt(&key, 0U, 999ULL, ct) == LWE_REGEV_D67_OK);
    assert(lwe_regev_d67_decrypt(&key, ct, &bit) == LWE_REGEV_D67_OK);
    assert(bit == 0U);
    assert(lwe_regev_d67_encrypt(&key, 1U, 1234ULL, ct2) == LWE_REGEV_D67_OK);
    assert(lwe_regev_d67_decrypt(&key, ct2, &bit) == LWE_REGEV_D67_OK);
    assert(bit == 1U);
    uint32_t ct3[LWE_REGEV_D67_N + 1U];
    assert(lwe_regev_d67_encrypt(&key, 0U, 999ULL, ct3) == LWE_REGEV_D67_OK);
    assert(memcmp(ct, ct3, sizeof(ct)) == 0);
    for (uint32_t j = 0U; j <= LWE_REGEV_D67_N; ++j) assert(ct2[j] < key.q);
    assert(lwe_regev_d67_init(&key, 4094U, 1ULL) == LWE_REGEV_D67_ERR_INVALID);
    assert(lwe_regev_d67_verify_guard(true) == LWE_REGEV_D67_OK);
    return 0;
}
