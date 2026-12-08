#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(blind_signature_d67_validate_len(1) == BLIND_SIGNATURE_D67_OK);
    blind_signature_d67_key_t key;
    assert(blind_signature_d67_init(&key, 10007ULL, 10039ULL, 65537ULL) == BLIND_SIGNATURE_D67_OK);
    assert(key.n == 100460273ULL);
    uint64_t msg = 12345ULL;
    uint64_t r = 2ULL;
    uint64_t blinded = 0U;
    uint64_t sig = 0U;
    uint64_t un = 0U;
    bool ok = false;
    assert(blind_signature_d67_blind(&key, msg, r, &blinded) == BLIND_SIGNATURE_D67_OK);
    assert(blinded != msg);
    assert(blind_signature_d67_sign(&key, blinded, &sig) == BLIND_SIGNATURE_D67_OK);
    assert(blind_signature_d67_unblind(&key, sig, r, &un) == BLIND_SIGNATURE_D67_OK);
    assert(blind_signature_d67_verify(&key, msg, un, &ok) == BLIND_SIGNATURE_D67_OK);
    assert(ok);
    ok = true;
    assert(blind_signature_d67_verify(&key, msg + 1U, un, &ok) == BLIND_SIGNATURE_D67_OK);
    assert(!ok);
    assert(blind_signature_d67_blind(&key, key.n, r, &blinded) == BLIND_SIGNATURE_D67_ERR_BOUNDS);
    assert(blind_signature_d67_verify_guard(true) == BLIND_SIGNATURE_D67_OK);
    return 0;
}
