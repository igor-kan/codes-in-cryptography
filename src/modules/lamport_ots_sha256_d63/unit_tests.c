#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(lamport_ots_sha256_d63_validate_len(1) == LAMPORT_OTS_SHA256_D63_OK);
    uint8_t abc[32];
    static const uint8_t abc_expect[32] = {
        0xbaU, 0x78U, 0x16U, 0xbfU, 0x8fU, 0x01U, 0xcfU, 0xeaU,
        0x41U, 0x41U, 0x40U, 0xdeU, 0x5dU, 0xaeU, 0x22U, 0x23U,
        0xb0U, 0x03U, 0x61U, 0xa3U, 0x96U, 0x17U, 0x7aU, 0x9cU,
        0xb4U, 0x10U, 0xffU, 0x61U, 0xf2U, 0x00U, 0x15U, 0xadU
    };
    sha256_d63((const uint8_t*)"abc", 3U, abc);
    assert(memcmp(abc, abc_expect, 32U) == 0);
    uint8_t empty[32];
    static const uint8_t empty_expect[32] = {
        0xe3U, 0xb0U, 0xc4U, 0x42U, 0x98U, 0xfcU, 0x1cU, 0x14U,
        0x9aU, 0xfbU, 0xf4U, 0xc8U, 0x99U, 0x6fU, 0xb9U, 0x24U,
        0x27U, 0xaeU, 0x41U, 0xe4U, 0x64U, 0x9bU, 0x93U, 0x4cU,
        0xa4U, 0x95U, 0x99U, 0x1bU, 0x78U, 0x52U, 0xb8U, 0x55U
    };
    sha256_d63(NULL, 0U, empty);
    assert(memcmp(empty, empty_expect, 32U) == 0);
    uint8_t changed[32];
    sha256_d63((const uint8_t*)"abd", 3U, changed);
    assert(memcmp(changed, abc, 32U) != 0);
    lamport_sk_d63_t sk;
    lamport_pk_d63_t pk;
    lamport_sig_d63_t sig;
    lamport_keygen_d63(&sk, &pk, 0x0123456789abcdefULL);
    const uint8_t message[5] = {0x10U, 0x20U, 0x30U, 0x40U, 0x50U};
    lamport_sign_d63(&sk, message, sizeof message, &sig);
    assert(lamport_verify_d63(&pk, message, sizeof message, &sig));
    uint8_t bad_msg[5];
    memcpy(bad_msg, message, sizeof message);
    bad_msg[2] ^= 0x01U;
    assert(!lamport_verify_d63(&pk, bad_msg, sizeof bad_msg, &sig));
    lamport_sig_d63_t bad_sig;
    memcpy(&bad_sig, &sig, sizeof sig);
    bad_sig.sig[3][0] ^= 0x01U;
    assert(!lamport_verify_d63(&pk, message, sizeof message, &bad_sig));
    lamport_pk_d63_t bad_pk;
    memcpy(&bad_pk, &pk, sizeof pk);
    bad_pk.pk[7][31] ^= 0x01U;
    assert(!lamport_verify_d63(&bad_pk, message, sizeof message, &sig));
    assert(!lamport_verify_d63(NULL, message, sizeof message, &sig));
    assert(lamport_ots_sha256_d63_verify_guard(true) == LAMPORT_OTS_SHA256_D63_OK);
    return 0;
}
