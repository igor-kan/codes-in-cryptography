#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(chaum_pedersen_d67_validate_len(1) == CHAUM_PEDERSEN_D67_OK);
    chaum_pedersen_d67_key_t key;
    assert(chaum_pedersen_d67_init(&key, 1000003ULL, 2ULL, 123ULL, 456ULL) == CHAUM_PEDERSEN_D67_OK);
    uint64_t a = 0U;
    uint64_t b = 0U;
    uint64_t s = 0U;
    bool ok = false;
    assert(chaum_pedersen_d67_prove(&key, 999ULL, 7777ULL, &a, &b, &s) == CHAUM_PEDERSEN_D67_OK);
    assert(chaum_pedersen_d67_verify(&key, a, b, 7777ULL, s, &ok) == CHAUM_PEDERSEN_D67_OK);
    assert(ok);
    ok = true;
    assert(chaum_pedersen_d67_verify(&key, a, b, 7777ULL, (s + 1U) % key.order, &ok) == CHAUM_PEDERSEN_D67_OK);
    assert(!ok);
    uint64_t a2 = 0U;
    uint64_t b2 = 0U;
    uint64_t s2 = 0U;
    assert(chaum_pedersen_d67_prove(&key, 4242ULL, 13ULL, &a2, &b2, &s2) == CHAUM_PEDERSEN_D67_OK);
    assert(chaum_pedersen_d67_verify(&key, a2, b2, 13ULL, s2, &ok) == CHAUM_PEDERSEN_D67_OK);
    assert(ok);
    assert(chaum_pedersen_d67_verify_guard(true) == CHAUM_PEDERSEN_D67_OK);
    return 0;
}
