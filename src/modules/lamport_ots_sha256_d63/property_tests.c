#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(lamport_ots_sha256_d63_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    lamport_sk_d63_t sk;
    lamport_pk_d63_t pk;
    lamport_keygen_d63(&sk, &pk, 0xfeedfacecafebeefULL);
    lamport_sk_d63_t sk2;
    lamport_pk_d63_t pk2;
    lamport_keygen_d63(&sk2, &pk2, 0xfeedfacecafebeefULL);
    assert(memcmp(&pk, &pk2, sizeof pk) == 0);
    lamport_keygen_d63(&sk2, &pk2, 0xfeedfacecafebeeeULL);
    assert(memcmp(&pk, &pk2, sizeof pk) != 0);
    for (size_t len = 0U; len <= 24U; ++len) {
        uint8_t msg[24];
        for (size_t i = 0U; i < len; ++i) msg[i] = (uint8_t)(i * 13U + 1U);
        lamport_sig_d63_t sig;
        lamport_sign_d63(&sk, msg, len, &sig);
        assert(lamport_verify_d63(&pk, msg, len, &sig));
        lamport_sig_d63_t sig2;
        lamport_sign_d63(&sk, msg, len, &sig2);
        assert(memcmp(&sig, &sig2, sizeof sig) == 0);
        if (len > 0U) {
            uint8_t mutated[24];
            memcpy(mutated, msg, len);
            mutated[len / 2U] ^= 0x04U;
            assert(!lamport_verify_d63(&pk, mutated, len, &sig));
        }
        uint8_t digest[32];
        sha256_d63(msg, len, digest);
        uint8_t digest2[32];
        sha256_d63(msg, len, digest2);
        assert(memcmp(digest, digest2, 32U) == 0);
    }
    return 0;
}
