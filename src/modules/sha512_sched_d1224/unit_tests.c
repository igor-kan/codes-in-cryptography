#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(sha512_sched_d1224_validate_len(1) == SHA512_SCHED_D1224_OK);
    uint64_t st[8] = {1,2,3,4,5,6,7,8};
    uint8_t blk[128]; memset(blk, 0, sizeof(blk)); blk[0] = 0x61;
    sha512_compress_d1224(st, blk);
    assert(st[0] != 1ULL && st[7] != 8ULL);
    assert(sha512_sched_d1224_verify_guard(true) == SHA512_SCHED_D1224_OK);
    return 0;
}
