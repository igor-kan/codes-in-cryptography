#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(dh_key_exchange_d68_validate_len(1) == DH_KEY_EXCHANGE_D68_OK);
    dh_key_exchange_d68_params_t params;
    assert(dh_key_exchange_d68_init(&params, 1000003ULL, 2ULL) == DH_KEY_EXCHANGE_D68_OK);
    uint64_t pub_a = 0U;
    uint64_t pub_b = 0U;
    uint64_t sec_a = 0U;
    uint64_t sec_b = 0U;
    assert(dh_key_exchange_d68_public(&params, 12345ULL, &pub_a) == DH_KEY_EXCHANGE_D68_OK);
    assert(dh_key_exchange_d68_public(&params, 67890ULL, &pub_b) == DH_KEY_EXCHANGE_D68_OK);
    assert(pub_a != pub_b);
    assert(dh_key_exchange_d68_shared(&params, 12345ULL, pub_b, &sec_a) == DH_KEY_EXCHANGE_D68_OK);
    assert(dh_key_exchange_d68_shared(&params, 67890ULL, pub_a, &sec_b) == DH_KEY_EXCHANGE_D68_OK);
    assert(sec_a == sec_b);
    assert(sec_a > 1U && sec_a < params.p);
    assert(dh_key_exchange_d68_init(&params, 1000004ULL, 2ULL) == DH_KEY_EXCHANGE_D68_ERR_INVALID);
    assert(dh_key_exchange_d68_verify_guard(true) == DH_KEY_EXCHANGE_D68_OK);
    return 0;
}
