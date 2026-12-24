#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(keccak_f1600_d1224_validate_len(1) == KECCAK_F1600_D1224_OK);
    uint64_t a[25]; memset(a, 0, sizeof(a));
    keccak_f1600_d1224(a);
    assert(a[0] == 0xf1258f7940e1dde7ULL);
    assert(keccak_f1600_d1224_verify_guard(true) == KECCAK_F1600_D1224_OK);
    return 0;
}
