#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(salsa20_core_d1224_validate_len(1) == SALSA20_CORE_D1224_OK);
    uint32_t in[16]; memset(in, 0, sizeof(in)); in[0] = 0x61707865U; in[5] = 0x3320646eU;
    uint32_t out[16]; salsa20_core_d1224(in, out);
    assert(out[0] != in[0] && out[15] != 0U);
    assert(salsa20_core_d1224_verify_guard(true) == SALSA20_CORE_D1224_OK);
    return 0;
}
