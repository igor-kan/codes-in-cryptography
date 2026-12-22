#include "interface.h"
#include <math.h>
#include <string.h>

static int route_spiral_letter_d72(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static void route_spiral_order_d72(size_t rows, size_t cols, size_t len, size_t* order, size_t* count) {
    size_t k = 0U;
    if (rows == 0U || cols == 0U) {
        *count = 0U;
        return;
    }
    int top = 0;
    int bottom = (int)rows - 1;
    int left = 0;
    int right = (int)cols - 1;
    while (top <= bottom && left <= right) {
        for (int c = left; c <= right; ++c) {
            size_t idx = (size_t)top * cols + (size_t)c;
            if (idx < len) order[k++] = idx;
        }
        ++top;
        for (int r = top; r <= bottom; ++r) {
            size_t idx = (size_t)r * cols + (size_t)right;
            if (idx < len) order[k++] = idx;
        }
        --right;
        if (top <= bottom && left <= right) {
            for (int c = right; c >= left; --c) {
                size_t idx = (size_t)bottom * cols + (size_t)c;
                if (idx < len) order[k++] = idx;
            }
            --bottom;
        }
        if (top <= bottom && left <= right) {
            for (int r = bottom; r >= top; --r) {
                size_t idx = (size_t)r * cols + (size_t)left;
                if (idx < len) order[k++] = idx;
            }
            ++left;
        }
    }
    *count = k;
}

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_init(route_spiral_cipher_d72_t* cipher, uint8_t cols) {
    if (cipher == NULL) return ROUTE_SPIRAL_CIPHER_D72_ERR_NULL;
    cipher->ready = 0U;
    if (cols < 1U || cols > ROUTE_SPIRAL_CIPHER_D72_MAX_COLS) return ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS;
    cipher->cols = cols;
    cipher->ready = 1U;
    return ROUTE_SPIRAL_CIPHER_D72_OK;
}

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_encrypt(const route_spiral_cipher_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return ROUTE_SPIRAL_CIPHER_D72_ERR_NULL;
    if (in == NULL && len != 0U) return ROUTE_SPIRAL_CIPHER_D72_ERR_NULL;
    if (cipher->ready != 1U) return ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID;
    if (len > ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT) return ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS;
    char src[ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = route_spiral_letter_d72(in[i]);
        if (v < 0) return ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    size_t cols = (size_t)cipher->cols;
    size_t rows = (len + cols - 1U) / cols;
    size_t order[ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT];
    size_t count = 0U;
    route_spiral_order_d72(rows, cols, len, order, &count);
    if (count != len) return ROUTE_SPIRAL_CIPHER_D72_ERR_INVARIANT;
    for (size_t k = 0U; k < len; ++k) out[k] = src[order[k]];
    return ROUTE_SPIRAL_CIPHER_D72_OK;
}

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_decrypt(const route_spiral_cipher_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return ROUTE_SPIRAL_CIPHER_D72_ERR_NULL;
    if (in == NULL && len != 0U) return ROUTE_SPIRAL_CIPHER_D72_ERR_NULL;
    if (cipher->ready != 1U) return ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID;
    if (len > ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT) return ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS;
    char src[ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT];
    for (size_t i = 0U; i < len; ++i) {
        int v = route_spiral_letter_d72(in[i]);
        if (v < 0) return ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID;
        src[i] = (char)('A' + v);
    }
    size_t cols = (size_t)cipher->cols;
    size_t rows = (len + cols - 1U) / cols;
    size_t order[ROUTE_SPIRAL_CIPHER_D72_MAX_TEXT];
    size_t count = 0U;
    route_spiral_order_d72(rows, cols, len, order, &count);
    if (count != len) return ROUTE_SPIRAL_CIPHER_D72_ERR_INVARIANT;
    for (size_t k = 0U; k < len; ++k) out[order[k]] = src[k];
    return ROUTE_SPIRAL_CIPHER_D72_OK;
}
