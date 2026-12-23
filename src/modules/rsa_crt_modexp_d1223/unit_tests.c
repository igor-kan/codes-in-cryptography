#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(rsa_crt_modexp_d1223_validate_len(1) == RSA_CRT_MODEXP_D1223_OK);
    uint64_t p = 1000000007ULL, q = 1000000009ULL, qinv = 500000004ULL;
    uint64_t n = p * q;
    assert(crt_pow_d1223(12345ULL, 17ULL, p, q, qinv) == mod_pow_g_d1223(12345ULL, 17ULL, n));
    assert(rsa_crt_modexp_d1223_verify_guard(true) == RSA_CRT_MODEXP_D1223_OK);
    return 0;
}
