#include "interface.h"
#include <math.h>
#include <string.h>

static int nihilist_letter_d72(char c) {
    int raw;
    if (c >= 'A' && c <= 'Z') raw = (int)(c - 'A');
    else if (c >= 'a' && c <= 'z') raw = (int)(c - 'a');
    else return -1;
    if (raw == 9) return 8;
    if (raw > 9) return raw - 1;
    return raw;
}

static char nihilist_char_d72(int v) {
    int raw = (v < 9) ? v : v + 1;
    return (char)('A' + raw);
}

static int nihilist_coord_d72(int v) {
    int row = v / 5 + 1;
    int col = v % 5 + 1;
    return row * 10 + col;
}

static int nihilist_decode_coord_d72(int coord) {
    if (coord < 11 || coord > 55) return -1;
    int row = coord / 10;
    int col = coord % 10;
    if (row < 1 || row > 5 || col < 1 || col > 5) return -1;
    return (row - 1) * 5 + (col - 1);
}

nihilist_cipher_d72_err_t nihilist_cipher_d72_init(nihilist_cipher_d72_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return NIHILIST_CIPHER_D72_ERR_NULL;
    cipher->ready = 0U;
    if (klen < 1U || klen > NIHILIST_CIPHER_D72_MAX_KEY) return NIHILIST_CIPHER_D72_ERR_BOUNDS;
    for (size_t i = 0U; i < klen; ++i) {
        int v = nihilist_letter_d72(key[i]);
        if (v < 0) return NIHILIST_CIPHER_D72_ERR_INVALID;
        cipher->key_coord[i] = (uint8_t)nihilist_coord_d72(v);
    }
    cipher->klen = klen;
    cipher->ready = 1U;
    return NIHILIST_CIPHER_D72_OK;
}

nihilist_cipher_d72_err_t nihilist_cipher_d72_encrypt(const nihilist_cipher_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return NIHILIST_CIPHER_D72_ERR_NULL;
    if (in == NULL && len != 0U) return NIHILIST_CIPHER_D72_ERR_NULL;
    if (cipher->ready != 1U) return NIHILIST_CIPHER_D72_ERR_INVALID;
    if (len > NIHILIST_CIPHER_D72_MAX_TEXT) return NIHILIST_CIPHER_D72_ERR_BOUNDS;
    size_t p = 0U;
    for (size_t i = 0U; i < len; ++i) {
        int v = nihilist_letter_d72(in[i]);
        if (v < 0) return NIHILIST_CIPHER_D72_ERR_INVALID;
        int sum = nihilist_coord_d72(v) + (int)cipher->key_coord[i % cipher->klen];
        out[p++] = (char)('0' + (sum / 100) % 10);
        out[p++] = (char)('0' + (sum / 10) % 10);
        out[p++] = (char)('0' + sum % 10);
    }
    if (p != len * 3U) return NIHILIST_CIPHER_D72_ERR_INVARIANT;
    return NIHILIST_CIPHER_D72_OK;
}

nihilist_cipher_d72_err_t nihilist_cipher_d72_decrypt(const nihilist_cipher_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return NIHILIST_CIPHER_D72_ERR_NULL;
    if (in == NULL && len != 0U) return NIHILIST_CIPHER_D72_ERR_NULL;
    if (cipher->ready != 1U) return NIHILIST_CIPHER_D72_ERR_INVALID;
    if (len % 3U != 0U) return NIHILIST_CIPHER_D72_ERR_INVALID;
    size_t outlen = len / 3U;
    if (outlen > NIHILIST_CIPHER_D72_MAX_TEXT) return NIHILIST_CIPHER_D72_ERR_BOUNDS;
    for (size_t i = 0U; i < outlen; ++i) {
        size_t base = i * 3U;
        for (size_t k = 0U; k < 3U; ++k) {
            if (in[base + k] < '0' || in[base + k] > '9') return NIHILIST_CIPHER_D72_ERR_INVALID;
        }
        int code = (int)(in[base] - '0') * 100 + (int)(in[base + 1U] - '0') * 10 + (int)(in[base + 2U] - '0');
        int diff = code - (int)cipher->key_coord[i % cipher->klen];
        int v = nihilist_decode_coord_d72(diff);
        if (v < 0) return NIHILIST_CIPHER_D72_ERR_INVALID;
        out[i] = nihilist_char_d72(v);
    }
    return NIHILIST_CIPHER_D72_OK;
}
