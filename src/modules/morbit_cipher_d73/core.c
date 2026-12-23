#include "interface.h"
#include <math.h>
#include <string.h>

static const char* const morbit_morse_d73[26] = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--.."
};

static int morbit_letter_d73(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

morbit_cipher_d73_err_t morbit_cipher_d73_init(morbit_cipher_d73_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return MORBIT_CIPHER_D73_ERR_NULL;
    cipher->ready = 0U;
    if (klen > MORBIT_CIPHER_D73_MAX_KEY) return MORBIT_CIPHER_D73_ERR_BOUNDS;
    uint8_t seen[26] = {0U};
    uint8_t seq[9];
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = morbit_letter_d73(key[i]);
        if (v < 0) return MORBIT_CIPHER_D73_ERR_INVALID;
        if (seen[v] == 0U && count < 9U) {
            seen[v] = 1U;
            seq[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 26 && count < 9U; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            seq[count++] = (uint8_t)v;
        }
    }
    if (count != 9U) return MORBIT_CIPHER_D73_ERR_INVARIANT;
    uint8_t order[9];
    for (size_t i = 0U; i < 9U; ++i) order[i] = (uint8_t)i;
    for (size_t a = 1U; a < 9U; ++a) {
        uint8_t tmp = order[a];
        size_t b = a;
        while (b > 0U && seq[order[b - 1U]] > seq[tmp]) {
            order[b] = order[b - 1U];
            b -= 1U;
        }
        order[b] = tmp;
    }
    for (size_t d = 0U; d < 9U; ++d) {
        uint8_t pair_index = order[d];
        cipher->pair_to_digit[pair_index] = (uint8_t)(d + 1U);
        cipher->digit_to_pair[d + 1U] = pair_index;
    }
    cipher->digit_to_pair[0] = 0U;
    cipher->ready = 1U;
    return MORBIT_CIPHER_D73_OK;
}

morbit_cipher_d73_err_t morbit_cipher_d73_encrypt(const morbit_cipher_d73_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return MORBIT_CIPHER_D73_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return MORBIT_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return MORBIT_CIPHER_D73_ERR_INVALID;
    if (len > MORBIT_CIPHER_D73_MAX_TEXT) return MORBIT_CIPHER_D73_ERR_BOUNDS;
    uint8_t syms[MORBIT_CIPHER_D73_MAX_SYM];
    size_t ns = 0U;
    for (size_t i = 0U; i < len; ++i) {
        int v = morbit_letter_d73(in[i]);
        if (v < 0) return MORBIT_CIPHER_D73_ERR_INVALID;
        const char* code = morbit_morse_d73[v];
        for (size_t k = 0U; code[k] != (char)0; ++k) {
            if (ns >= MORBIT_CIPHER_D73_MAX_SYM) return MORBIT_CIPHER_D73_ERR_BOUNDS;
            syms[ns++] = (code[k] == '-') ? 1U : 0U;
        }
        if (i + 1U < len) {
            if (ns >= MORBIT_CIPHER_D73_MAX_SYM) return MORBIT_CIPHER_D73_ERR_BOUNDS;
            syms[ns++] = 2U;
        }
    }
    if (ns % 2U != 0U) {
        if (ns >= MORBIT_CIPHER_D73_MAX_SYM) return MORBIT_CIPHER_D73_ERR_BOUNDS;
        syms[ns++] = 2U;
    }
    size_t nchars = ns / 2U;
    if (nchars > MORBIT_CIPHER_D73_MAX_ENC) return MORBIT_CIPHER_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < nchars; ++i) {
        size_t pair_index = (size_t)syms[i * 2U] * 3U + (size_t)syms[i * 2U + 1U];
        if (pair_index >= 9U) return MORBIT_CIPHER_D73_ERR_INVARIANT;
        out[i] = (char)('0' + (int)cipher->pair_to_digit[pair_index]);
    }
    *out_len = nchars;
    return MORBIT_CIPHER_D73_OK;
}

morbit_cipher_d73_err_t morbit_cipher_d73_decrypt(const morbit_cipher_d73_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return MORBIT_CIPHER_D73_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return MORBIT_CIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return MORBIT_CIPHER_D73_ERR_INVALID;
    if (len > MORBIT_CIPHER_D73_MAX_ENC) return MORBIT_CIPHER_D73_ERR_BOUNDS;
    uint8_t syms[MORBIT_CIPHER_D73_MAX_SYM];
    size_t ns = 0U;
    for (size_t i = 0U; i < len; ++i) {
        if (in[i] < '1' || in[i] > '9') return MORBIT_CIPHER_D73_ERR_INVALID;
        size_t digit = (size_t)(in[i] - '0');
        size_t pair_index = (size_t)cipher->digit_to_pair[digit];
        if (pair_index >= 9U) return MORBIT_CIPHER_D73_ERR_INVARIANT;
        syms[ns++] = (uint8_t)(pair_index / 3U);
        syms[ns++] = (uint8_t)(pair_index % 3U);
    }
    while (ns > 0U && syms[ns - 1U] == 2U) ns -= 1U;
    if (len > 0U && ns == 0U) return MORBIT_CIPHER_D73_ERR_INVALID;
    size_t k = 0U;
    size_t i = 0U;
    while (i < ns) {
        size_t start = i;
        while (i < ns && syms[i] != 2U) i += 1U;
        size_t clen = i - start;
        if (clen == 0U || clen >= 8U) return MORBIT_CIPHER_D73_ERR_INVALID;
        char buf[8];
        for (size_t j = 0U; j < clen; ++j) buf[j] = (syms[start + j] == 1U) ? '-' : '.';
        buf[clen] = (char)0;
        int found = -1;
        for (int v = 0; v < 26; ++v) {
            if (strcmp(buf, morbit_morse_d73[v]) == 0) { found = v; break; }
        }
        if (found < 0) return MORBIT_CIPHER_D73_ERR_INVALID;
        if (k >= MORBIT_CIPHER_D73_MAX_TEXT) return MORBIT_CIPHER_D73_ERR_BOUNDS;
        out[k++] = (char)('A' + found);
        if (i < ns && syms[i] == 2U) i += 1U;
    }
    *out_len = k;
    return MORBIT_CIPHER_D73_OK;
}
