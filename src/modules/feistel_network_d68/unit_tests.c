#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(feistel_network_d68_validate_len(1) == FEISTEL_NETWORK_D68_OK);
    feistel_network_d68_t ctx;
    const uint32_t key[8] = {1U, 2U, 3U, 4U, 5U, 6U, 7U, 8U};
    assert(feistel_network_d68_init(&ctx, key, 8U) == FEISTEL_NETWORK_D68_OK);
    uint64_t ct = 0U;
    uint64_t rt = 0U;
    assert(feistel_network_d68_encrypt(&ctx, 0x0123456789abcdefULL, &ct) == FEISTEL_NETWORK_D68_OK);
    assert(ct != 0x0123456789abcdefULL);
    assert(feistel_network_d68_decrypt(&ctx, ct, &rt) == FEISTEL_NETWORK_D68_OK);
    assert(rt == 0x0123456789abcdefULL);
    const uint32_t other[8] = {8U, 7U, 6U, 5U, 4U, 3U, 2U, 1U};
    feistel_network_d68_t ctx2;
    assert(feistel_network_d68_init(&ctx2, other, 8U) == FEISTEL_NETWORK_D68_OK);
    uint64_t ct2 = 0U;
    assert(feistel_network_d68_encrypt(&ctx2, 0x0123456789abcdefULL, &ct2) == FEISTEL_NETWORK_D68_OK);
    assert(ct != ct2);
    assert(feistel_network_d68_init(&ctx, key, 9U) == FEISTEL_NETWORK_D68_ERR_BOUNDS);
    assert(feistel_network_d68_verify_guard(true) == FEISTEL_NETWORK_D68_OK);
    return 0;
}
