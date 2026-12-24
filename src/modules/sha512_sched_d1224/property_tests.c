#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(sha512_sched_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint64_t s1[8] = {1,2,3,4,5,6,7,8}, s2[8] = {1,2,3,4,5,6,7,8};
    uint8_t b1[128], b2[128]; memset(b1,0,128); memset(b2,0,128); b2[63]=1;
    sha512_compress_d1224(s1, b1); sha512_compress_d1224(s2, b2);
    assert(s1[0] != s2[0]);
    return 0;
}
