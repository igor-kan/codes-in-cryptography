#include "interface.h"
#include <math.h>
#include <string.h>

static int vigenere_letter_d68(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

vigenere_d68_err_t vigenere_d68_init(vigenere_d68_key_t* key, const char* k, size_t klen) {
    if (key == NULL || k == NULL) return VIGENERE_D68_ERR_NULL;
    if (klen < 1U || klen > VIGENERE_D68_MAX_KEY) return VIGENERE_D68_ERR_BOUNDS;
    for (size_t i = 0U; i < klen; ++i) {
        int v = vigenere_letter_d68(k[i]);
        if (v < 0) return VIGENERE_D68_ERR_INVALID;
        key->shift[i] = (uint8_t)v;
    }
    key->klen = klen;
    return VIGENERE_D68_OK;
}

static vigenere_d68_err_t vigenere_run_d68(const vigenere_d68_key_t* key, const char* in, size_t len, char* out, int dir) {
    if (key == NULL || out == NULL) return VIGENERE_D68_ERR_NULL;
    if (in == NULL && len != 0U) return VIGENERE_D68_ERR_NULL;
    if (key->klen < 1U || key->klen > VIGENERE_D68_MAX_KEY) return VIGENERE_D68_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int v = vigenere_letter_d68(in[i]);
        if (v < 0) return VIGENERE_D68_ERR_INVALID;
        int s = (int)key->shift[i % key->klen];
        int shifted = (v + dir * s) % 26;
        if (shifted < 0) shifted += 26;
        out[i] = (char)('A' + shifted);
    }
    return VIGENERE_D68_OK;
}

vigenere_d68_err_t vigenere_d68_encrypt(const vigenere_d68_key_t* key, const char* in, size_t len, char* out) {
    return vigenere_run_d68(key, in, len, out, 1);
}

vigenere_d68_err_t vigenere_d68_decrypt(const vigenere_d68_key_t* key, const char* in, size_t len, char* out) {
    return vigenere_run_d68(key, in, len, out, -1);
}
