#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(shamir_gf257_d1223_validate_len(1) == SHAMIR_GF257_D1223_OK);
    const int poly[3] = {199, 42, 13};
    sss_share_t sh[5];
    for (int i = 0; i < 5; ++i) { sh[i].x = i + 1; sh[i].y = sss_eval_d1223(poly, 3, i + 1); }
    sss_share_t sub[3] = {sh[0], sh[2], sh[4]};
    assert(sss_recover_d1223(sub, 3) == 199);
    assert(shamir_gf257_d1223_verify_guard(true) == SHAMIR_GF257_D1223_OK);
    return 0;
}
