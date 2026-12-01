#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(balloon_kdf_d64_validate_len(1) == BALLOON_KDF_D64_OK);
    uint8_t secret[8] = {'p','a','s','s','w','o','r','d'};
    uint8_t salt_a[8] = {1U,2U,3U,4U,5U,6U,7U,8U};
    uint8_t salt_b[8] = {8U,7U,6U,5U,4U,3U,2U,1U};
    uint8_t k1[32];
    uint8_t k2[32];
    uint8_t k3[32];
    balloon_kdf_d64(secret, 8U, salt_a, 8U, k1);
    balloon_kdf_d64(secret, 8U, salt_a, 8U, k2);
    balloon_kdf_d64(secret, 8U, salt_b, 8U, k3);
    assert(memcmp(k1, k2, 32U) == 0);
    assert(memcmp(k1, k3, 32U) != 0);
    assert(balloon_scratch_words_d64() == 32U);
    assert(balloon_kdf_d64_verify_guard(true) == BALLOON_KDF_D64_OK);
    return 0;
}
