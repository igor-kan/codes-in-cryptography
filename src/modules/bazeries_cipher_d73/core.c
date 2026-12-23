#include "interface.h"
#include <math.h>
#include <string.h>

static int bazeries_letter_d73(char c) {
    int raw;
    if (c >= 'A' && c <= 'Z') raw = (int)(c - 'A');
    else if (c >= 'a' && c <= 'z') raw = (int)(c - 'a');
    else return -1;
    if (raw == 9) return 8;
    if (raw > 9) return raw - 1;
    return raw;
}

static char bazeries_char_d73(int v) {
    int raw = (v < 9) ? v : v + 1;
    return (char)('A' + raw);
}

static void bazeries_reverse_blocks_d73(uint8_t* digits, size_t len, const uint8_t* num, size_t nlen) {
    size_t idx = 0U;
    size_t bi = 0U;
    while (idx < len) {
        size_t blk = (size_t)num[bi % nlen];
        if (blk > len - idx) blk = len - idx;
        for (size_t a = 0U; a < blk / 2U; ++a) {
            uint8_t tmp = digits[idx + a];
            digits[idx + a] = digits[idx + blk - 1U - a];
            digits[idx + blk - 1U - a] = tmp;
        }
        idx += blk;
        bi += 1U;
    }
}

bazeries_cipher_d73_err_t bazeries_cipher_d73_init(bazeries_cipher_d73_t* cipher, const char* key, size_t klen, const char* num, size_t nlen) {
    if (cipher == NULL || key == NULL || num == NULL) return BAZERIES_CIPHER_D73_ERR_NULL;
    cipher->ready = 0U;
    if (klen > BAZERIES_CIPHER_D73_MAX_KEY || nlen < 1U || nlen > BAZERIES_CIPHER_D73_MAX_NUM) return BAZERIES_CIPHER_D73_ERR_BOUNDS;
    uint8_t seen[25] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = bazeries_letter_d73(key[i]);
        if (v < 0) return BAZERIES_CIPHER_D73_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->sq[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 25; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->sq[count++] = (uint8_t)v;
        }
    }
    if (count != 25U) return BAZERIES_CIPHER_D73_ERR_INVARIANT;
    for (size_t i = 0U; i < 25U; ++i) cipher->pos[cipher->sq[i]] = (uint8_t)i;
    for (size_t i = 0U; i < nlen; ++i) {
        if (num[i] < '1' || num[i] > '9') return BAZERIES_CIPHER_D73_ERR_INVALID;
        cipher->num[i] = (uint8_t)(num[i] - '0');
    }
    cipher->nlen = nlen;
    cipher->ready = 1U;
    return BAZERIES_CIPHER_D73_OK;
}

bazeries_cipher_d73_err_t bazeries_cipher_d73_encrypt(const bazeries_cipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return BAZERIES_CIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return BAZERIES_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return BAZERIES_CIPHER_D73_ERR_INVALID;
    if (len > BAZERIES_CIPHER_D73_MAX_TEXT) return BAZERIES_CIPHER_D73_ERR_BOUNDS;
    uint8_t digits[BAZERIES_CIPHER_D73_MAX_ENC];
    size_t d = 0U;
    for (size_t i = 0U; i < len; ++i) {
        int v = bazeries_letter_d73(in[i]);
        if (v < 0) return BAZERIES_CIPHER_D73_ERR_INVALID;
        int p = (int)cipher->pos[v];
        int row = p / 5 + 1;
        int col = p % 5 + 1;
        digits[d++] = (uint8_t)row;
        digits[d++] = (uint8_t)col;
    }
    bazeries_reverse_blocks_d73(digits, d, cipher->num, cipher->nlen);
    for (size_t i = 0U; i < d; ++i) out[i] = (char)('0' + (int)digits[i]);
    return BAZERIES_CIPHER_D73_OK;
}

bazeries_cipher_d73_err_t bazeries_cipher_d73_decrypt(const bazeries_cipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return BAZERIES_CIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return BAZERIES_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return BAZERIES_CIPHER_D73_ERR_INVALID;
    if (len > BAZERIES_CIPHER_D73_MAX_ENC) return BAZERIES_CIPHER_D73_ERR_BOUNDS;
    if (len % 2U != 0U) return BAZERIES_CIPHER_D73_ERR_INVALID;
    uint8_t digits[BAZERIES_CIPHER_D73_MAX_ENC];
    for (size_t i = 0U; i < len; ++i) {
        if (in[i] < '0' || in[i] > '9') return BAZERIES_CIPHER_D73_ERR_INVALID;
        digits[i] = (uint8_t)(in[i] - '0');
    }
    bazeries_reverse_blocks_d73(digits, len, cipher->num, cipher->nlen);
    size_t outlen = len / 2U;
    if (outlen > BAZERIES_CIPHER_D73_MAX_TEXT) return BAZERIES_CIPHER_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < outlen; ++i) {
        int row = (int)digits[i * 2U];
        int col = (int)digits[i * 2U + 1U];
        if (row < 1 || row > 5 || col < 1 || col > 5) return BAZERIES_CIPHER_D73_ERR_INVALID;
        int v = (row - 1) * 5 + (col - 1);
        if (v < 0 || v > 24) return BAZERIES_CIPHER_D73_ERR_INVARIANT;
        out[i] = bazeries_char_d73((int)cipher->sq[v]);
    }
    return BAZERIES_CIPHER_D73_OK;
}
