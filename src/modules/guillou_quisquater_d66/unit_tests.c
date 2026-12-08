#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(guillou_quisquater_d66_validate_len(1) == GUILLOU_QUISQUATER_D66_OK);
    guillou_quisquater_d66_key_t key;
    assert(guillou_quisquater_d66_keygen(&key, 10007ULL, 10009ULL, 65537ULL, 999ULL) == GUILLOU_QUISQUATER_D66_OK);
    const uint8_t msg[5] = {'h','e','l','l','o'};
    uint64_t c = 0U;
    uint64_t z = 0U;
    bool ok = false;
    assert(guillou_quisquater_d66_sign(&key, msg, 5U, 4242ULL, &c, &z) == GUILLOU_QUISQUATER_D66_OK);
    assert(guillou_quisquater_d66_verify(&key, msg, 5U, c, z, &ok) == GUILLOU_QUISQUATER_D66_OK);
    assert(ok);
    const uint8_t bad[5] = {'h','e','l','l','x'};
    ok = true;
    assert(guillou_quisquater_d66_verify(&key, bad, 5U, c, z, &ok) == GUILLOU_QUISQUATER_D66_OK);
    assert(!ok);
    uint64_t z2 = (z + 1U) % key.n;
    ok = true;
    assert(guillou_quisquater_d66_verify(&key, msg, 5U, c, z2, &ok) == GUILLOU_QUISQUATER_D66_OK);
    assert(!ok);
    assert(guillou_quisquater_d66_verify_guard(true) == GUILLOU_QUISQUATER_D66_OK);
    return 0;
}
