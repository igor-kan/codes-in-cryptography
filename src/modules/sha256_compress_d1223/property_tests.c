#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(sha256_compress_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t m1[4] = {1,2,3,4}, m2[4] = {1,2,3,5};
    uint8_t d1[32], d2[32];
    sha256_digest_d1223(m1, 4, d1); sha256_digest_d1223(m2, 4, d2);
    assert(memcmp(d1, d2, 32) != 0);
    return 0;
}
