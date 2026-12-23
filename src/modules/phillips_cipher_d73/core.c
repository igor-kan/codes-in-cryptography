#include "interface.h"
#include <math.h>
#include <string.h>

static int phillips_letter_d73(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

phillips_cipher_d73_err_t phillips_cipher_d73_init(phillips_cipher_d73_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return PHILLIPS_CIPHER_D73_ERR_NULL;
    cipher->ready = 0U;
    if (klen > PHILLIPS_CIPHER_D73_MAX_KEY) return PHILLIPS_CIPHER_D73_ERR_BOUNDS;
    uint8_t seen[26] = {0U};
    uint8_t base[26];
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = phillips_letter_d73(key[i]);
        if (v < 0) return PHILLIPS_CIPHER_D73_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            base[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 26; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            base[count++] = (uint8_t)v;
        }
    }
    if (count != 26U) return PHILLIPS_CIPHER_D73_ERR_INVARIANT;
    for (size_t s = 0U; s < 8U; ++s) {
        for (size_t i = 0U; i < 26U; ++i) {
            cipher->table[s][i] = base[(i + s) % 26U];
        }
    }
    cipher->ready = 1U;
    return PHILLIPS_CIPHER_D73_OK;
}

phillips_cipher_d73_err_t phillips_cipher_d73_encrypt(const phillips_cipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return PHILLIPS_CIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return PHILLIPS_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return PHILLIPS_CIPHER_D73_ERR_INVALID;
    if (len > PHILLIPS_CIPHER_D73_MAX_TEXT) return PHILLIPS_CIPHER_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int v = phillips_letter_d73(in[i]);
        if (v < 0) return PHILLIPS_CIPHER_D73_ERR_INVALID;
        out[i] = (char)('A' + (int)cipher->table[i % 8U][v]);
    }
    return PHILLIPS_CIPHER_D73_OK;
}

phillips_cipher_d73_err_t phillips_cipher_d73_decrypt(const phillips_cipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return PHILLIPS_CIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return PHILLIPS_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return PHILLIPS_CIPHER_D73_ERR_INVALID;
    if (len > PHILLIPS_CIPHER_D73_MAX_TEXT) return PHILLIPS_CIPHER_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int c = phillips_letter_d73(in[i]);
        if (c < 0) return PHILLIPS_CIPHER_D73_ERR_INVALID;
        int found = -1;
        for (int p = 0; p < 26; ++p) {
            if ((int)cipher->table[i % 8U][p] == c) { found = p; break; }
        }
        if (found < 0) return PHILLIPS_CIPHER_D73_ERR_INVARIANT;
        out[i] = (char)('A' + found);
    }
    return PHILLIPS_CIPHER_D73_OK;
}
