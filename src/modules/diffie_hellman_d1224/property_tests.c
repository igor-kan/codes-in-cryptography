#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(diffie_hellman_d1224_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    dh_pair_t a = dh_keygen_d1224(42ULL), b = dh_keygen_d1224(99ULL);
    assert(dh_shared_d1224(b.pub, a.priv) != a.pub);
    return 0;
}
