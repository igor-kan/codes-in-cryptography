#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(hill_cipher_mod26_d64_validate_len(1) == HILL_CIPHER_MOD26_D64_OK);
    hill_key_d64_t key;
    int32_t mat[9] = {1, 2, 3, 0, 1, 4, 5, 6, 0};
    assert(hill_set_key_d64(&key, mat) == HILL_CIPHER_MOD26_D64_OK);
    uint8_t plain[12] = {'A','T','T','A','C','K','A','T','D','A','W','N'};
    uint8_t enc[12];
    uint8_t dec[12];
    hill_encrypt_block_d64(&key, plain, enc, 12U);
    assert(memcmp(plain, enc, 12U) != 0);
    hill_decrypt_block_d64(&key, enc, dec, 12U);
    assert(memcmp(plain, dec, 12U) == 0);
    for (size_t i = 0U; i < 12U; ++i) assert(enc[i] >= 'A' && enc[i] <= 'Z');
    int32_t singular[9] = {0, 0, 0, 0, 0, 0, 0, 0, 0};
    hill_key_d64_t bad;
    assert(hill_set_key_d64(&bad, singular) == HILL_CIPHER_MOD26_D64_ERR_INVALID);
    assert(hill_cipher_mod26_d64_verify_guard(true) == HILL_CIPHER_MOD26_D64_OK);
    return 0;
}
