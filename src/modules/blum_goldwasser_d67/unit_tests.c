#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(blum_goldwasser_d67_validate_len(1) == BLUM_GOLDWASSER_D67_OK);
    blum_goldwasser_d67_key_t key;
    uint8_t src[12];
    uint8_t enc[12];
    uint8_t dec[12];
    uint8_t enc2[12];
    for (size_t i = 0U; i < 12U; ++i) src[i] = (uint8_t)(i * 19U + 3U);
    assert(blum_goldwasser_d67_init(&key, 10007ULL, 10039ULL) == BLUM_GOLDWASSER_D67_OK);
    assert(key.n == 100460273ULL);
    uint64_t xf = 0U;
    uint64_t xf2 = 0U;
    assert(blum_goldwasser_d67_encrypt(&key, src, 12U, 123456789ULL, enc, &xf) == BLUM_GOLDWASSER_D67_OK);
    assert(xf < key.n && xf != 0U);
    assert(blum_goldwasser_d67_decrypt(&key, enc, 12U, xf, dec) == BLUM_GOLDWASSER_D67_OK);
    assert(memcmp(src, dec, 12U) == 0);
    assert(blum_goldwasser_d67_encrypt(&key, src, 12U, 123456789ULL, enc2, &xf2) == BLUM_GOLDWASSER_D67_OK);
    assert(xf == xf2 && memcmp(enc, enc2, 12U) == 0);
    enc[5] ^= 0x40U;
    assert(blum_goldwasser_d67_decrypt(&key, enc, 12U, xf, dec) == BLUM_GOLDWASSER_D67_OK);
    assert(memcmp(src, dec, 12U) != 0);
    assert(blum_goldwasser_d67_init(&key, 10005ULL, 10039ULL) == BLUM_GOLDWASSER_D67_ERR_INVALID);
    assert(blum_goldwasser_d67_verify_guard(true) == BLUM_GOLDWASSER_D67_OK);
    return 0;
}
