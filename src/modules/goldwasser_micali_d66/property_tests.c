#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(goldwasser_micali_d66_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    goldwasser_micali_d66_key_t key;
    assert(goldwasser_micali_d66_init(&key, 10007ULL, 10039ULL) == GOLDWASSER_MICALI_D66_OK);
    for (unsigned t = 0U; t < 6U; ++t) {
        uint8_t bits[8];
        for (size_t i = 0U; i < 8U; ++i) bits[i] = (uint8_t)((t + (unsigned)i) & 1U);
        uint8_t ct[32];
        uint8_t pt[8];
        size_t ctlen = 0U;
        size_t ptlen = 0U;
        assert(goldwasser_micali_d66_encrypt(&key, bits, 8U, (uint64_t)(t * 777U + 3U), ct, sizeof(ct), &ctlen) == GOLDWASSER_MICALI_D66_OK);
        assert(goldwasser_micali_d66_decrypt(&key, ct, ctlen, pt, sizeof(pt), &ptlen) == GOLDWASSER_MICALI_D66_OK);
        assert(ptlen == 8U && memcmp(bits, pt, 8U) == 0);
    }
    return 0;
}
