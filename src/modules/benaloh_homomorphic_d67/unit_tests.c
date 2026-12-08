#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(benaloh_homomorphic_d67_validate_len(1) == BENALOH_HOMOMORPHIC_D67_OK);
    benaloh_homomorphic_d67_key_t key;
    uint64_t c1 = 0U;
    uint64_t c2 = 0U;
    uint64_t csum = 0U;
    uint32_t m = 999U;
    assert(benaloh_homomorphic_d67_init(&key, 113ULL, 131ULL, 7U) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(key.n == 14803ULL && key.r == 7U);
    assert(benaloh_homomorphic_d67_encrypt(&key, 3U, 5ULL, &c1) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(benaloh_homomorphic_d67_encrypt(&key, 3U, 5ULL, &c2) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(c1 == c2);
    assert(benaloh_homomorphic_d67_decrypt(&key, c1, &m) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(m == 3U);
    assert(benaloh_homomorphic_d67_encrypt(&key, 4U, 9ULL, &c2) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(benaloh_homomorphic_d67_add(&key, c1, c2, &csum) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(benaloh_homomorphic_d67_decrypt(&key, csum, &m) == BENALOH_HOMOMORPHIC_D67_OK);
    assert(m == 0U);
    assert(benaloh_homomorphic_d67_encrypt(&key, 7U, 5ULL, &c1) == BENALOH_HOMOMORPHIC_D67_ERR_BOUNDS);
    assert(benaloh_homomorphic_d67_init(&key, 113ULL, 131ULL, 4U) == BENALOH_HOMOMORPHIC_D67_ERR_INVALID);
    assert(benaloh_homomorphic_d67_verify_guard(true) == BENALOH_HOMOMORPHIC_D67_OK);
    return 0;
}
