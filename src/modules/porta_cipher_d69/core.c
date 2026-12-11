#include "interface.h"
#include <math.h>
#include <string.h>

static int porta_value_d69(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static int porta_transform_d69(int x, int g) {
    if (x < 13) return 13 + ((x + g) % 13);
    int y = ((x - 13) - g) % 13;
    if (y < 0) y += 13;
    return y;
}

static porta_cipher_d69_err_t porta_run_d69(const porta_cipher_d69_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return PORTA_CIPHER_D69_ERR_NULL;
    if (in == NULL && len != 0U) return PORTA_CIPHER_D69_ERR_NULL;
    if (len > PORTA_CIPHER_D69_MAX_TEXT) return PORTA_CIPHER_D69_ERR_BOUNDS;
    if (cipher->klen < 1U || cipher->klen > PORTA_CIPHER_D69_MAX_KEY) return PORTA_CIPHER_D69_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int x = porta_value_d69(in[i]);
        if (x < 0) return PORTA_CIPHER_D69_ERR_INVALID;
        int g = (int)cipher->group[i % cipher->klen];
        out[i] = (char)('A' + porta_transform_d69(x, g));
    }
    return PORTA_CIPHER_D69_OK;
}

porta_cipher_d69_err_t porta_cipher_d69_init(porta_cipher_d69_t* cipher, const char* keyword, size_t klen) {
    if (cipher == NULL || keyword == NULL) return PORTA_CIPHER_D69_ERR_NULL;
    if (klen < 1U || klen > PORTA_CIPHER_D69_MAX_KEY) return PORTA_CIPHER_D69_ERR_BOUNDS;
    for (size_t i = 0U; i < klen; ++i) {
        int v = porta_value_d69(keyword[i]);
        if (v < 0) return PORTA_CIPHER_D69_ERR_INVALID;
        cipher->group[i] = (uint8_t)(v / 2);
    }
    cipher->klen = klen;
    return PORTA_CIPHER_D69_OK;
}

porta_cipher_d69_err_t porta_cipher_d69_encrypt(const porta_cipher_d69_t* cipher, const char* in, size_t len, char* out) {
    return porta_run_d69(cipher, in, len, out);
}

porta_cipher_d69_err_t porta_cipher_d69_decrypt(const porta_cipher_d69_t* cipher, const char* in, size_t len, char* out) {
    return porta_run_d69(cipher, in, len, out);
}
