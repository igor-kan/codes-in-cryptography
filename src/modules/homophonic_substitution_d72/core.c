#include "interface.h"
#include <math.h>
#include <string.h>

static int homophonic_letter_d72(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

homophonic_substitution_d72_err_t homophonic_substitution_d72_init(homophonic_substitution_d72_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL;
    cipher->ready = 0U;
    if (klen > HOMOPHONIC_SUBSTITUTION_D72_MAX_KEY) return HOMOPHONIC_SUBSTITUTION_D72_ERR_BOUNDS;
    uint8_t seen[26] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = homophonic_letter_d72(key[i]);
        if (v < 0) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->letters[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 26; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->letters[count++] = (uint8_t)v;
        }
    }
    if (count != 26U) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVARIANT;
    for (int d = 0; d < 100; ++d) cipher->lookup[d] = (int8_t)-1;
    for (size_t s = 0U; s < 78U; ++s) {
        int letter = (int)cipher->letters[s / 3U];
        int code = (int)((s * 37U + 11U) % 100U);
        cipher->codes[letter][s % 3U] = (uint8_t)code;
        cipher->lookup[code] = (int8_t)letter;
    }
    cipher->ready = 1U;
    return HOMOPHONIC_SUBSTITUTION_D72_OK;
}

homophonic_substitution_d72_err_t homophonic_substitution_d72_encrypt(const homophonic_substitution_d72_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL;
    if (cipher->ready != 1U) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
    if (len > HOMOPHONIC_SUBSTITUTION_D72_MAX_TEXT) return HOMOPHONIC_SUBSTITUTION_D72_ERR_BOUNDS;
    uint8_t used[26] = {0U};
    size_t k = 0U;
    for (size_t i = 0U; i < len; ++i) {
        int v = homophonic_letter_d72(in[i]);
        if (v < 0) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
        size_t slot = (size_t)used[v] % 3U;
        used[v] = (uint8_t)(used[v] + 1U);
        int code = (int)cipher->codes[v][slot];
        out[k++] = (char)('0' + code / 10);
        out[k++] = (char)('0' + code % 10);
    }
    *out_len = k;
    return HOMOPHONIC_SUBSTITUTION_D72_OK;
}

homophonic_substitution_d72_err_t homophonic_substitution_d72_decrypt(const homophonic_substitution_d72_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return HOMOPHONIC_SUBSTITUTION_D72_ERR_NULL;
    if (cipher->ready != 1U) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
    if (len > HOMOPHONIC_SUBSTITUTION_D72_MAX_ENC) return HOMOPHONIC_SUBSTITUTION_D72_ERR_BOUNDS;
    if (len % 2U != 0U) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
    size_t k = 0U;
    for (size_t i = 0U; i < len; i += 2U) {
        if (in[i] < '0' || in[i] > '9' || in[i + 1U] < '0' || in[i + 1U] > '9') return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
        int code = (int)(in[i] - '0') * 10 + (int)(in[i + 1U] - '0');
        int letter = (int)cipher->lookup[code];
        if (letter < 0) return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
        if (k >= HOMOPHONIC_SUBSTITUTION_D72_MAX_TEXT) return HOMOPHONIC_SUBSTITUTION_D72_ERR_BOUNDS;
        out[k++] = (char)('A' + letter);
    }
    *out_len = k;
    return HOMOPHONIC_SUBSTITUTION_D72_OK;
}
