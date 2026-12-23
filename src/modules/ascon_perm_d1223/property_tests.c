#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(ascon_perm_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint64_t a[5] = {1, 2, 3, 4, 5}, b[5] = {1, 2, 3, 4, 4};
    ascon_p12_d1223(a); ascon_p12_d1223(b);
    for (int i = 0; i < 5; ++i) assert(a[i] != b[i]);
    return 0;
}
