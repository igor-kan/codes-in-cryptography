#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(hmac_sha256_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t k1[4] = {1,2,3,4}, k2[4] = {1,2,3,5}, msg[4] = {9,9,9,9};
    uint8_t t1[32], t2[32];
    hmac_sha256_d1223(k1, 4, msg, 4, t1); hmac_sha256_d1223(k2, 4, msg, 4, t2);
    assert(memcmp(t1, t2, 32) != 0);
    return 0;
}
