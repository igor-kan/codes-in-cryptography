#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(blum_goldwasser_d67_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    blum_goldwasser_d67_key_t key;
    assert(blum_goldwasser_d67_init(&key, 10007ULL, 10039ULL) == BLUM_GOLDWASSER_D67_OK);
    for (size_t len = 1U; len <= 40U; len += 7U) {
        uint8_t src[40];
        uint8_t enc[40];
        uint8_t dec[40];
        for (size_t i = 0U; i < len; ++i) src[i] = (uint8_t)(i * 11U + (uint8_t)len);
        uint64_t xf = 0U;
        assert(blum_goldwasser_d67_encrypt(&key, src, len, (uint64_t)(len * 7919U + 5U), enc, &xf) == BLUM_GOLDWASSER_D67_OK);
        assert(blum_goldwasser_d67_decrypt(&key, enc, len, xf, dec) == BLUM_GOLDWASSER_D67_OK);
        assert(memcmp(src, dec, len) == 0);
    }
    return 0;
}
