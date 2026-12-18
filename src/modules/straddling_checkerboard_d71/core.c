#include "interface.h"
#include <math.h>
#include <string.h>

static int straddling_letter_d71(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_init(straddling_checkerboard_d71_t* cipher, const char* key, size_t klen) {
    if (cipher == NULL || key == NULL) return STRADDLING_CHECKERBOARD_D71_ERR_NULL;
    cipher->ready = 0U;
    for (size_t d = 0U; d < 10U; ++d) cipher->top_slot[d] = (int8_t)-1;
    if (klen > STRADDLING_CHECKERBOARD_D71_MAX_KEY) return STRADDLING_CHECKERBOARD_D71_ERR_BOUNDS;
    uint8_t seen[26] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = straddling_letter_d71(key[i]);
        if (v < 0) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->letters[count] = (uint8_t)v;
            count += 1U;
        }
    }
    for (int v = 0; v < 26; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->letters[count] = (uint8_t)v;
            count += 1U;
        }
    }
    static const uint8_t top_digits[8] = {0U, 1U, 3U, 4U, 5U, 7U, 8U, 9U};
    for (size_t slot = 0U; slot < 8U; ++slot) {
        cipher->top_slot[top_digits[slot]] = (int8_t)slot;
    }
    if (count != 26U) return STRADDLING_CHECKERBOARD_D71_ERR_INVARIANT;
    cipher->ready = 1U;
    return STRADDLING_CHECKERBOARD_D71_OK;
}

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_encrypt(const straddling_checkerboard_d71_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return STRADDLING_CHECKERBOARD_D71_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return STRADDLING_CHECKERBOARD_D71_ERR_NULL;
    if (cipher->ready != 1U) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
    if (len > STRADDLING_CHECKERBOARD_D71_MAX_TEXT) return STRADDLING_CHECKERBOARD_D71_ERR_BOUNDS;
    size_t k = 0U;
    for (size_t i = 0U; i < len; ++i) {
        int v = straddling_letter_d71(in[i]);
        if (v < 0) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
        size_t slot = 26U;
        for (size_t j = 0U; j < 26U; ++j) {
            if (cipher->letters[j] == (uint8_t)v) {
                slot = j;
                break;
            }
        }
        if (slot == 26U) return STRADDLING_CHECKERBOARD_D71_ERR_INVARIANT;
        if (slot < 8U) {
            int digit = -1;
            for (int d = 0; d < 10; ++d) {
                if (cipher->top_slot[d] == (int)slot) {
                    digit = d;
                    break;
                }
            }
            if (digit < 0) return STRADDLING_CHECKERBOARD_D71_ERR_INVARIANT;
            out[k++] = (char)('0' + digit);
        } else if (slot < 18U) {
            out[k++] = '2';
            out[k++] = (char)('0' + (int)(slot - 8U));
        } else {
            out[k++] = '6';
            out[k++] = (char)('0' + (int)(slot - 18U));
        }
    }
    *out_len = k;
    return STRADDLING_CHECKERBOARD_D71_OK;
}

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_decrypt(const straddling_checkerboard_d71_t* cipher, const char* in, size_t len, char* out, size_t* out_len) {
    if (cipher == NULL || out == NULL || out_len == NULL) return STRADDLING_CHECKERBOARD_D71_ERR_NULL;
    *out_len = 0U;
    if (in == NULL && len != 0U) return STRADDLING_CHECKERBOARD_D71_ERR_NULL;
    if (cipher->ready != 1U) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
    if (len > STRADDLING_CHECKERBOARD_D71_MAX_ENC) return STRADDLING_CHECKERBOARD_D71_ERR_BOUNDS;
    size_t k = 0U;
    size_t i = 0U;
    while (i < len) {
        char c = in[i];
        uint8_t slot;
        if (c == '2' || c == '6') {
            if (i + 1U >= len) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
            char d = in[i + 1U];
            if (d < '0' || d > '9') return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
            int col = (int)(d - '0');
            if (c == '2') {
                slot = (uint8_t)(8 + col);
            } else {
                if (col > 7) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
                slot = (uint8_t)(18 + col);
            }
            i += 2U;
        } else if (c >= '0' && c <= '9') {
            int s = (int)cipher->top_slot[(int)(c - '0')];
            if (s < 0) return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
            slot = (uint8_t)s;
            i += 1U;
        } else {
            return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
        }
        if (k >= STRADDLING_CHECKERBOARD_D71_MAX_TEXT) return STRADDLING_CHECKERBOARD_D71_ERR_BOUNDS;
        out[k++] = (char)('A' + cipher->letters[slot]);
    }
    *out_len = k;
    return STRADDLING_CHECKERBOARD_D71_OK;
}
