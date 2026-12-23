#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(hkdf_expand_d1223_validate_len(1) == HKDF_EXPAND_D1223_OK);
    const uint8_t ikm[6] = {1,2,3,4,5,6}, ia[3] = {'k','e','1'}, ib[3] = {'k','e','2'};
    kdf_prk_t prk = kdf_extract_d1223(42ULL, ikm, 6);
    uint8_t oa[16], ob[16];
    kdf_expand_d1223(prk, ia, 3, oa, 16); kdf_expand_d1223(prk, ib, 3, ob, 16);
    assert(memcmp(oa, ob, 16) != 0);
    assert(hkdf_expand_d1223_verify_guard(true) == HKDF_EXPAND_D1223_OK);
    return 0;
}
