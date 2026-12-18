#include "interface.h"
#include <math.h>
#include <string.h>

static int beaufort_letter_d71(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static beaufort_cipher_d71_err_t beaufort_run_d71(const beaufort_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return BEAUFORT_CIPHER_D71_ERR_NULL;
    if (in == NULL && len != 0U) return BEAUFORT_CIPHER_D71_ERR_NULL;
    if (len > BEAUFORT_CIPHER_D71_MAX_TEXT) return BEAUFORT_CIPHER_D71_ERR_BOUNDS;
    if (cipher->klen < 1U || cipher->klen > BEAUFORT_CIPHER_D71_MAX_KEY) return BEAUFORT_CIPHER_D71_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int x = beaufort_letter_d71(in[i]);
        if (x < 0) return BEAUFORT_CIPHER_D71_ERR_INVALID;
        int k = (int)cipher->key[i % cipher->klen];
        int y = k - x;
        y %= 26;
        if (y < 0) y += 26;
        out[i] = (char)('A' + y);
    }
    return BEAUFORT_CIPHER_D71_OK;
}

beaufort_cipher_d71_err_t beaufort_cipher_d71_init(beaufort_cipher_d71_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return BEAUFORT_CIPHER_D71_ERR_NULL;
    if (klen < 1U || klen > BEAUFORT_CIPHER_D71_MAX_KEY) return BEAUFORT_CIPHER_D71_ERR_BOUNDS;
    for (size_t i = 0U; i < klen; ++i) {
        int v = beaufort_letter_d71(key[i]);
        if (v < 0) return BEAUFORT_CIPHER_D71_ERR_INVALID;
        cipher->key[i] = (uint8_t)v;
    }
    cipher->klen = klen;
    return BEAUFORT_CIPHER_D71_OK;
}

beaufort_cipher_d71_err_t beaufort_cipher_d71_encrypt(const beaufort_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    return beaufort_run_d71(cipher, in, len, out);
}

beaufort_cipher_d71_err_t beaufort_cipher_d71_decrypt(const beaufort_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    return beaufort_run_d71(cipher, in, len, out);
}
