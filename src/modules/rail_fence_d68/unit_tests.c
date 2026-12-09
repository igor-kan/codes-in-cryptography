#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(rail_fence_d68_validate_len(1) == RAIL_FENCE_D68_OK);
    rail_fence_d68_t cipher;
    assert(rail_fence_d68_init(&cipher, 3U) == RAIL_FENCE_D68_OK);
    const char* pt = "WEAREDISCOVEREDFLEEATONCE";
    char ct[32];
    char rt[32];
    assert(rail_fence_d68_encrypt(&cipher, pt, 25U, ct) == RAIL_FENCE_D68_OK);
    assert(memcmp(ct, "WECRLTEERDSOEEFEAOCAIVDEN", 25U) == 0);
    assert(rail_fence_d68_decrypt(&cipher, ct, 25U, rt) == RAIL_FENCE_D68_OK);
    assert(memcmp(pt, rt, 25U) == 0);
    assert(rail_fence_d68_init(&cipher, 0U) == RAIL_FENCE_D68_ERR_BOUNDS);
    assert(rail_fence_d68_verify_guard(true) == RAIL_FENCE_D68_OK);
    return 0;
}
