#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(goldwasser_micali_d66_validate_len(1) == GOLDWASSER_MICALI_D66_OK);
    goldwasser_micali_d66_key_t key;
    assert(goldwasser_micali_d66_init(&key, 10007ULL, 10039ULL) == GOLDWASSER_MICALI_D66_OK);
    assert(key.k == 4U);
    uint8_t bits[8] = {1U,0U,1U,1U,0U,0U,1U,0U};
    uint8_t ct[32];
    uint8_t pt[8];
    size_t ctlen = 0U;
    size_t ptlen = 0U;
    assert(goldwasser_micali_d66_encrypt(&key, bits, 8U, 12345ULL, ct, sizeof(ct), &ctlen) == GOLDWASSER_MICALI_D66_OK);
    assert(ctlen == 32U);
    assert(goldwasser_micali_d66_decrypt(&key, ct, ctlen, pt, sizeof(pt), &ptlen) == GOLDWASSER_MICALI_D66_OK);
    assert(ptlen == 8U);
    assert(memcmp(bits, pt, 8U) == 0);
    uint8_t ct2[32];
    size_t ct2len = 0U;
    assert(goldwasser_micali_d66_encrypt(&key, bits, 8U, 999ULL, ct2, sizeof(ct2), &ct2len) == GOLDWASSER_MICALI_D66_OK);
    assert(memcmp(ct, ct2, 32U) != 0);
    assert(goldwasser_micali_d66_verify_guard(true) == GOLDWASSER_MICALI_D66_OK);
    return 0;
}
