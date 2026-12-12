#include "interface.h"
#include <math.h>
#include <string.h>

static size_t scytale_col_len_d70(size_t len, size_t cols, size_t col) {
    if (col >= len) return 0U;
    return (len - 1U - col) / cols + 1U;
}

scytale_transposition_d70_err_t scytale_transposition_d70_init(scytale_transposition_d70_t* cipher, size_t cols) {
    if (cipher == NULL) return SCYTALE_TRANSPOSITION_D70_ERR_NULL;
    if (cols < 1U || cols > SCYTALE_TRANSPOSITION_D70_MAX_COLS) return SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS;
    cipher->cols = cols;
    return SCYTALE_TRANSPOSITION_D70_OK;
}

scytale_transposition_d70_err_t scytale_transposition_d70_encrypt(const scytale_transposition_d70_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return SCYTALE_TRANSPOSITION_D70_ERR_NULL;
    if (in == NULL && len != 0U) return SCYTALE_TRANSPOSITION_D70_ERR_NULL;
    if (len > SCYTALE_TRANSPOSITION_D70_MAX_TEXT) return SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS;
    size_t cols = cipher->cols;
    if (cols < 1U || cols > SCYTALE_TRANSPOSITION_D70_MAX_COLS) return SCYTALE_TRANSPOSITION_D70_ERR_INVALID;
    size_t k = 0U;
    for (size_t col = 0U; col < cols; ++col) {
        for (size_t i = col; i < len; i += cols) out[k++] = in[i];
    }
    return (k == len) ? SCYTALE_TRANSPOSITION_D70_OK : SCYTALE_TRANSPOSITION_D70_ERR_INVARIANT;
}

scytale_transposition_d70_err_t scytale_transposition_d70_decrypt(const scytale_transposition_d70_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return SCYTALE_TRANSPOSITION_D70_ERR_NULL;
    if (in == NULL && len != 0U) return SCYTALE_TRANSPOSITION_D70_ERR_NULL;
    if (len > SCYTALE_TRANSPOSITION_D70_MAX_TEXT) return SCYTALE_TRANSPOSITION_D70_ERR_BOUNDS;
    size_t cols = cipher->cols;
    if (cols < 1U || cols > SCYTALE_TRANSPOSITION_D70_MAX_COLS) return SCYTALE_TRANSPOSITION_D70_ERR_INVALID;
    size_t starts[SCYTALE_TRANSPOSITION_D70_MAX_COLS];
    size_t acc = 0U;
    for (size_t col = 0U; col < cols; ++col) {
        starts[col] = acc;
        acc += scytale_col_len_d70(len, cols, col);
    }
    if (acc != len) return SCYTALE_TRANSPOSITION_D70_ERR_INVARIANT;
    for (size_t i = 0U; i < len; ++i) {
        size_t row = i / cols;
        size_t col = i % cols;
        size_t src = starts[col] + row;
        if (src >= len) return SCYTALE_TRANSPOSITION_D70_ERR_INVARIANT;
        out[i] = in[src];
    }
    return SCYTALE_TRANSPOSITION_D70_OK;
}
