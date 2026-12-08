#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(guillou_quisquater_d66_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    guillou_quisquater_d66_key_t key;
    assert(guillou_quisquater_d66_keygen(&key, 10007ULL, 10009ULL, 65537ULL, 12345ULL) == GUILLOU_QUISQUATER_D66_OK);
    for (unsigned t = 0U; t < 5U; ++t) {
        uint8_t msg[6] = {'m','s','g',(uint8_t)('0' + t),'!','?'};
        uint64_t c = 0U;
        uint64_t z = 0U;
        bool ok = false;
        assert(guillou_quisquater_d66_sign(&key, msg, 6U, (uint64_t)(100U + t * 37U), &c, &z) == GUILLOU_QUISQUATER_D66_OK);
        assert(guillou_quisquater_d66_verify(&key, msg, 6U, c, z, &ok) == GUILLOU_QUISQUATER_D66_OK);
        assert(ok);
        msg[3] = (uint8_t)(msg[3] ^ 0x01U);
        ok = true;
        assert(guillou_quisquater_d66_verify(&key, msg, 6U, c, z, &ok) == GUILLOU_QUISQUATER_D66_OK);
        assert(!ok);
    }
    return 0;
}
