#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(blind_signature_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    blind_signature_d67_key_t key;
    assert(blind_signature_d67_init(&key, 10007ULL, 10039ULL, 65537ULL) == BLIND_SIGNATURE_D67_OK);
    for (unsigned t = 0U; t < 18U; ++t) {
        uint64_t msg = (uint64_t)(t * 5171U + 211U) % key.n;
        uint64_t r = (uint64_t)(t * 13U) + 2U;
        uint64_t blinded = 0U;
        uint64_t sig = 0U;
        uint64_t un = 0U;
        bool ok = false;
        if (blind_signature_d67_blind(&key, msg, r, &blinded) != BLIND_SIGNATURE_D67_OK) continue;
        assert(blind_signature_d67_sign(&key, blinded, &sig) == BLIND_SIGNATURE_D67_OK);
        assert(blind_signature_d67_unblind(&key, sig, r, &un) == BLIND_SIGNATURE_D67_OK);
        assert(blind_signature_d67_verify(&key, msg, un, &ok) == BLIND_SIGNATURE_D67_OK);
        assert(ok);
    }
    return 0;
}
