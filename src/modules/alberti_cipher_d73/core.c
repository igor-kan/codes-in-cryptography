#include "interface.h"
#include <math.h>
#include <string.h>

static int alberti_letter_d73(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

alberti_cipher_d73_err_t alberti_cipher_d73_init(alberti_cipher_d73_t* cipher, const char* key, size_t klen, size_t period) {
    if (cipher == NULL || key == NULL) return ALBERTI_CIPHER_D73_ERR_NULL;
    cipher->ready = 0U;
    if (klen > ALBERTI_CIPHER_D73_MAX_KEY) return ALBERTI_CIPHER_D73_ERR_BOUNDS;
    if (period < 1U || period > ALBERTI_CIPHER_D73_MAX_PERIOD) return ALBERTI_CIPHER_D73_ERR_BOUNDS;
    uint8_t seen[26] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = alberti_letter_d73(key[i]);
        if (v < 0) return ALBERTI_CIPHER_D73_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->disk[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 26; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->disk[count++] = (uint8_t)v;
        }
    }
    if (count != 26U) return ALBERTI_CIPHER_D73_ERR_INVARIANT;
    cipher->period = period;
    cipher->ready = 1U;
    return ALBERTI_CIPHER_D73_OK;
}

alberti_cipher_d73_err_t alberti_cipher_d73_encrypt(const alberti_cipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return ALBERTI_CIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return ALBERTI_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return ALBERTI_CIPHER_D73_ERR_INVALID;
    if (len > ALBERTI_CIPHER_D73_MAX_TEXT) return ALBERTI_CIPHER_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int p = alberti_letter_d73(in[i]);
        if (p < 0) return ALBERTI_CIPHER_D73_ERR_INVALID;
        size_t shift = (i / cipher->period) % 26U;
        out[i] = (char)('A' + (int)cipher->disk[((size_t)p + shift) % 26U]);
    }
    return ALBERTI_CIPHER_D73_OK;
}

alberti_cipher_d73_err_t alberti_cipher_d73_decrypt(const alberti_cipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return ALBERTI_CIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return ALBERTI_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return ALBERTI_CIPHER_D73_ERR_INVALID;
    if (len > ALBERTI_CIPHER_D73_MAX_TEXT) return ALBERTI_CIPHER_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int c = alberti_letter_d73(in[i]);
        if (c < 0) return ALBERTI_CIPHER_D73_ERR_INVALID;
        int found = -1;
        for (int j = 0; j < 26; ++j) {
            if ((int)cipher->disk[j] == c) { found = j; break; }
        }
        if (found < 0) return ALBERTI_CIPHER_D73_ERR_INVARIANT;
        size_t shift = (i / cipher->period) % 26U;
        size_t p = ((size_t)found + 26U - shift) % 26U;
        out[i] = (char)('A' + (int)p);
    }
    return ALBERTI_CIPHER_D73_OK;
}
