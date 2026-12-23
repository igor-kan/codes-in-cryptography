#include "interface.h"
#include <math.h>
#include <string.h>

static int chaocipher_letter_d73(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static chaocipher_d73_err_t chaocipher_build_d73(uint8_t* alpha, const char* key, size_t klen) {
    uint8_t seen[26] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = chaocipher_letter_d73(key[i]);
        if (v < 0) return CHAOCIPHER_D73_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            alpha[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 26; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            alpha[count++] = (uint8_t)v;
        }
    }
    if (count != 26U) return CHAOCIPHER_D73_ERR_INVARIANT;
    return CHAOCIPHER_D73_OK;
}

static void chaocipher_rotate_d73(uint8_t* alpha, size_t idx) {
    if (idx == 0U) return;
    uint8_t tmp[26];
    for (size_t i = 0U; i < 26U; ++i) tmp[i] = alpha[(idx + i) % 26U];
    memcpy(alpha, tmp, 26U);
}

static void chaocipher_move_d73(uint8_t* alpha, size_t from, size_t to) {
    if (from == to) return;
    uint8_t v = alpha[from];
    if (from < to) {
        for (size_t i = from; i < to; ++i) alpha[i] = alpha[i + 1U];
    } else {
        for (size_t i = from; i > to; --i) alpha[i] = alpha[i - 1U];
    }
    alpha[to] = v;
}

static void chaocipher_advance_d73(chaocipher_d73_t* cipher, size_t idx) {
    chaocipher_rotate_d73(cipher->left, idx);
    chaocipher_move_d73(cipher->left, 1U, 13U);
    chaocipher_rotate_d73(cipher->right, idx);
    chaocipher_rotate_d73(cipher->right, 1U);
    chaocipher_move_d73(cipher->right, 2U, 13U);
    chaocipher_move_d73(cipher->right, 1U, 0U);
}

chaocipher_d73_err_t chaocipher_d73_init(chaocipher_d73_t* cipher, const char* lkey, size_t llen, const char* rkey, size_t rlen) {
    if (cipher == NULL || lkey == NULL || rkey == NULL) return CHAOCIPHER_D73_ERR_NULL;
    cipher->ready = 0U;
    if (llen > CHAOCIPHER_D73_MAX_KEY || rlen > CHAOCIPHER_D73_MAX_KEY) return CHAOCIPHER_D73_ERR_BOUNDS;
    chaocipher_d73_err_t e1 = chaocipher_build_d73(cipher->left, lkey, llen);
    if (e1 != CHAOCIPHER_D73_OK) return e1;
    chaocipher_d73_err_t e2 = chaocipher_build_d73(cipher->right, rkey, rlen);
    if (e2 != CHAOCIPHER_D73_OK) return e2;
    cipher->ready = 1U;
    return CHAOCIPHER_D73_OK;
}

chaocipher_d73_err_t chaocipher_d73_encrypt(const chaocipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return CHAOCIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return CHAOCIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return CHAOCIPHER_D73_ERR_INVALID;
    if (len > CHAOCIPHER_D73_MAX_TEXT) return CHAOCIPHER_D73_ERR_BOUNDS;
    chaocipher_d73_t state;
    memcpy(&state, cipher, sizeof(state));
    for (size_t i = 0U; i < len; ++i) {
        int p = chaocipher_letter_d73(in[i]);
        if (p < 0) return CHAOCIPHER_D73_ERR_INVALID;
        size_t idx = 26U;
        for (size_t j = 0U; j < 26U; ++j) {
            if ((int)state.right[j] == p) { idx = j; break; }
        }
        if (idx == 26U) return CHAOCIPHER_D73_ERR_INVARIANT;
        out[i] = (char)('A' + (int)state.left[idx]);
        chaocipher_advance_d73(&state, idx);
    }
    return CHAOCIPHER_D73_OK;
}

chaocipher_d73_err_t chaocipher_d73_decrypt(const chaocipher_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return CHAOCIPHER_D73_ERR_NULL;
    if (in == NULL && len != 0U) return CHAOCIPHER_D73_ERR_NULL;
    if (cipher->ready != 1U) return CHAOCIPHER_D73_ERR_INVALID;
    if (len > CHAOCIPHER_D73_MAX_TEXT) return CHAOCIPHER_D73_ERR_BOUNDS;
    chaocipher_d73_t state;
    memcpy(&state, cipher, sizeof(state));
    for (size_t i = 0U; i < len; ++i) {
        int c = chaocipher_letter_d73(in[i]);
        if (c < 0) return CHAOCIPHER_D73_ERR_INVALID;
        size_t idx = 26U;
        for (size_t j = 0U; j < 26U; ++j) {
            if ((int)state.left[j] == c) { idx = j; break; }
        }
        if (idx == 26U) return CHAOCIPHER_D73_ERR_INVARIANT;
        out[i] = (char)('A' + (int)state.right[idx]);
        chaocipher_advance_d73(&state, idx);
    }
    return CHAOCIPHER_D73_OK;
}
