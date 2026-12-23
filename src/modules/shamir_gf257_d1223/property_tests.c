#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(shamir_gf257_d1223_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const int poly[3] = {88, 17, 200};
    sss_share_t s1[3] = {{1, sss_eval_d1223(poly,3,1)},{2, sss_eval_d1223(poly,3,2)},{3, sss_eval_d1223(poly,3,3)}};
    sss_share_t s2[3] = {{2, sss_eval_d1223(poly,3,2)},{4, sss_eval_d1223(poly,3,4)},{5, sss_eval_d1223(poly,3,5)}};
    assert(sss_recover_d1223(s1, 3) == sss_recover_d1223(s2, 3));
    return 0;
}
