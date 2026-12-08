#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static const char trifid_cipher_alpha_d66[TRIFID_CIPHER_ALPHABET_D66 + 1U] = "ABCDEFGHIJKLMNOPQRSTUVWXYZ.";

trifid_cipher_d66_err_t trifid_cipher_d66_init(trifid_cipher_d66_t* cipher, const char* keyword, size_t period) {
    if (cipher == NULL) return TRIFID_CIPHER_D66_ERR_NULL;
    if (period < 1U || period > TRIFID_CIPHER_MAX_PERIOD_D66) return TRIFID_CIPHER_D66_ERR_BOUNDS;
    int used[TRIFID_CIPHER_ALPHABET_D66];
    for (int i = 0; i < (int)TRIFID_CIPHER_ALPHABET_D66; ++i) used[i] = 0;
    size_t pos = 0U;
    if (keyword != NULL) {
        for (const char* p = keyword; *p != 0; ++p) {
            char ch = *p;
            int a = -1;
            if (ch >= 'A' && ch <= 'Z') a = (int)(ch - 'A');
            else if (ch == '.') a = 26;
            if (a >= 0 && used[a] == 0) {
                used[a] = 1;
                cipher->cube[pos++] = trifid_cipher_alpha_d66[a];
            }
        }
    }
    for (int a = 0; a < 26; ++a) {
        if (used[a] == 0) {
            used[a] = 1;
            cipher->cube[pos++] = trifid_cipher_alpha_d66[a];
        }
    }
    if (used[26] == 0) {
        used[26] = 1;
        cipher->cube[pos++] = trifid_cipher_alpha_d66[26];
    }
    if (pos != TRIFID_CIPHER_ALPHABET_D66) return TRIFID_CIPHER_D66_ERR_INVALID;
    for (int i = 0; i < 256; ++i) cipher->map[i] = -1;
    for (size_t i = 0U; i < TRIFID_CIPHER_ALPHABET_D66; ++i) {
        cipher->map[(unsigned char)cipher->cube[i]] = (int16_t)i;
    }
    cipher->period = period;
    return TRIFID_CIPHER_D66_OK;
}

trifid_cipher_d66_err_t trifid_cipher_d66_encrypt(const trifid_cipher_d66_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return TRIFID_CIPHER_D66_ERR_NULL;
    if (in == NULL && len != 0U) return TRIFID_CIPHER_D66_ERR_NULL;
    size_t start = 0U;
    while (start < len) {
        size_t block = len - start;
        if (block > cipher->period) block = cipher->period;
        uint8_t rows[3][TRIFID_CIPHER_MAX_PERIOD_D66];
        for (size_t i = 0U; i < block; ++i) {
            int16_t idx = cipher->map[(unsigned char)in[start + i]];
            if (idx < 0) return TRIFID_CIPHER_D66_ERR_INVALID;
            rows[0][i] = (uint8_t)(idx / 9);
            rows[1][i] = (uint8_t)((idx % 9) / 3);
            rows[2][i] = (uint8_t)(idx % 3);
        }
        uint8_t seq[3U * TRIFID_CIPHER_MAX_PERIOD_D66];
        for (size_t k = 0U; k < 3U * block; ++k) {
            if (k < block) seq[k] = rows[0][k];
            else if (k < 2U * block) seq[k] = rows[1][k - block];
            else seq[k] = rows[2][k - 2U * block];
        }
        for (size_t i = 0U; i < block; ++i) {
            uint32_t idx = (uint32_t)seq[3U * i] * 9U + (uint32_t)seq[3U * i + 1U] * 3U + (uint32_t)seq[3U * i + 2U];
            out[start + i] = cipher->cube[idx];
        }
        start += block;
    }
    return TRIFID_CIPHER_D66_OK;
}

trifid_cipher_d66_err_t trifid_cipher_d66_decrypt(const trifid_cipher_d66_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return TRIFID_CIPHER_D66_ERR_NULL;
    if (in == NULL && len != 0U) return TRIFID_CIPHER_D66_ERR_NULL;
    size_t start = 0U;
    while (start < len) {
        size_t block = len - start;
        if (block > cipher->period) block = cipher->period;
        uint8_t seq[3U * TRIFID_CIPHER_MAX_PERIOD_D66];
        for (size_t j = 0U; j < block; ++j) {
            int16_t idx = cipher->map[(unsigned char)in[start + j]];
            if (idx < 0) return TRIFID_CIPHER_D66_ERR_INVALID;
            seq[3U * j] = (uint8_t)(idx / 9);
            seq[3U * j + 1U] = (uint8_t)((idx % 9) / 3);
            seq[3U * j + 2U] = (uint8_t)(idx % 3);
        }
        for (size_t i = 0U; i < block; ++i) {
            uint32_t idx = (uint32_t)seq[i] * 9U + (uint32_t)seq[block + i] * 3U + (uint32_t)seq[2U * block + i];
            out[start + i] = cipher->cube[idx];
        }
        start += block;
    }
    return TRIFID_CIPHER_D66_OK;
}
