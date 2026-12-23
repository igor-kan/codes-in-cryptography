#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(hkdf_expand_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const uint8_t ikm[4] = {9,8,7,6}, info[2] = {'a','b'};
    uint8_t o1[16], o2[16];
    kdf_expand_d1223(kdf_extract_d1223(1ULL, ikm, 4), info, 2, o1, 16);
    kdf_expand_d1223(kdf_extract_d1223(2ULL, ikm, 4), info, 2, o2, 16);
    assert(memcmp(o1, o2, 16) != 0);
    return 0;
}
