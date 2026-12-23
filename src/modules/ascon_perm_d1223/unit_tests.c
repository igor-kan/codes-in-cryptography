#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(ascon_perm_d1223_validate_len(1) == ASCON_PERM_D1223_OK);
    uint64_t s[5] = {0, 0, 0, 0, 0};
    ascon_p12_d1223(s);
    assert(s[0] != 0ULL && s[1] != 0ULL && s[4] != 0ULL);
    assert(ascon_perm_d1223_verify_guard(true) == ASCON_PERM_D1223_OK);
    return 0;
}
