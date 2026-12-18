#include "interface.h"
#include <math.h>
#include <string.h>

static int autokey_letter_d71(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

autokey_cipher_d71_err_t autokey_cipher_d71_init(autokey_cipher_d71_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return AUTOKEY_CIPHER_D71_ERR_NULL;
    if (klen < 1U || klen > AUTOKEY_CIPHER_D71_MAX_KEY) return AUTOKEY_CIPHER_D71_ERR_BOUNDS;
    for (size_t i = 0U; i < klen; ++i) {
        int v = autokey_letter_d71(key[i]);
        if (v < 0) return AUTOKEY_CIPHER_D71_ERR_INVALID;
        cipher->key[i] = (uint8_t)v;
    }
    cipher->klen = klen;
    return AUTOKEY_CIPHER_D71_OK;
}

autokey_cipher_d71_err_t autokey_cipher_d71_encrypt(const autokey_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return AUTOKEY_CIPHER_D71_ERR_NULL;
    if (in == NULL && len != 0U) return AUTOKEY_CIPHER_D71_ERR_NULL;
    if (len > AUTOKEY_CIPHER_D71_MAX_TEXT) return AUTOKEY_CIPHER_D71_ERR_BOUNDS;
    if (cipher->klen < 1U || cipher->klen > AUTOKEY_CIPHER_D71_MAX_KEY) return AUTOKEY_CIPHER_D71_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int p = autokey_letter_d71(in[i]);
        if (p < 0) return AUTOKEY_CIPHER_D71_ERR_INVALID;
        int shift;
        if (i < cipher->klen) {
            shift = (int)cipher->key[i];
        } else {
            int prev = autokey_letter_d71(in[i - cipher->klen]);
            if (prev < 0) return AUTOKEY_CIPHER_D71_ERR_INVALID;
            shift = prev;
        }
        out[i] = (char)('A' + ((p + shift) % 26));
    }
    return AUTOKEY_CIPHER_D71_OK;
}

autokey_cipher_d71_err_t autokey_cipher_d71_decrypt(const autokey_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return AUTOKEY_CIPHER_D71_ERR_NULL;
    if (in == NULL && len != 0U) return AUTOKEY_CIPHER_D71_ERR_NULL;
    if (len > AUTOKEY_CIPHER_D71_MAX_TEXT) return AUTOKEY_CIPHER_D71_ERR_BOUNDS;
    if (cipher->klen < 1U || cipher->klen > AUTOKEY_CIPHER_D71_MAX_KEY) return AUTOKEY_CIPHER_D71_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int c = autokey_letter_d71(in[i]);
        if (c < 0) return AUTOKEY_CIPHER_D71_ERR_INVALID;
        int shift;
        if (i < cipher->klen) {
            shift = (int)cipher->key[i];
        } else {
            shift = (int)(out[i - cipher->klen] - 'A');
        }
        int p = c - shift;
        p %= 26;
        if (p < 0) p += 26;
        out[i] = (char)('A' + p);
    }
    return AUTOKEY_CIPHER_D71_OK;
}
