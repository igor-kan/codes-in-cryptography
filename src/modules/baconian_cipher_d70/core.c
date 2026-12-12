#include "interface.h"
#include <math.h>
#include <string.h>

static int baconian_value_d70(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

baconian_cipher_d70_err_t baconian_cipher_d70_init(baconian_cipher_d70_t* cipher) {
    if (cipher == NULL) return BACONIAN_CIPHER_D70_ERR_NULL;
    cipher->groups = 0U;
    return BACONIAN_CIPHER_D70_OK;
}

baconian_cipher_d70_err_t baconian_cipher_d70_encrypt(const baconian_cipher_d70_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return BACONIAN_CIPHER_D70_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return BACONIAN_CIPHER_D70_ERR_NULL;
    if (len > BACONIAN_CIPHER_D70_MAX_TEXT) return BACONIAN_CIPHER_D70_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int v = baconian_value_d70(in[i]);
        if (v < 0) return BACONIAN_CIPHER_D70_ERR_INVALID;
        for (int b = 4; b >= 0; --b) {
            out[i * 5U + (size_t)(4 - b)] = ((v >> b) & 1) ? 'B' : 'A';
        }
    }
    *out_len = len * 5U;
    return BACONIAN_CIPHER_D70_OK;
}

baconian_cipher_d70_err_t baconian_cipher_d70_decrypt(const baconian_cipher_d70_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return BACONIAN_CIPHER_D70_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return BACONIAN_CIPHER_D70_ERR_NULL;
    if ((len % 5U) != 0U) return BACONIAN_CIPHER_D70_ERR_INVALID;
    size_t need = len / 5U;
    if (need > BACONIAN_CIPHER_D70_MAX_TEXT) return BACONIAN_CIPHER_D70_ERR_BOUNDS;
    for (size_t g = 0U; g < need; ++g) {
        int v = 0;
        for (size_t b = 0U; b < 5U; ++b) {
            char c = in[g * 5U + b];
            int bit;
            if (c == 'A' || c == 'B') bit = (c == 'B') ? 1 : 0;
            else return BACONIAN_CIPHER_D70_ERR_INVALID;
            v = (v << 1) | bit;
        }
        if (v > 25) return BACONIAN_CIPHER_D70_ERR_INVALID;
        out[g] = (char)('A' + v);
    }
    *out_len = need;
    return BACONIAN_CIPHER_D70_OK;
}
