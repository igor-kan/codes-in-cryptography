#include "interface.h"
#include <math.h>
#include <string.h>

static int gronfeld_letter_d70(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static gronfeld_cipher_d70_err_t gronfeld_run_d70(const gronfeld_cipher_d70_t* cipher, const char* in, size_t len, char* out, int decrypt) {
    if (cipher == NULL || out == NULL) return GRONFELD_CIPHER_D70_ERR_NULL;
    if (in == NULL && len != 0U) return GRONFELD_CIPHER_D70_ERR_NULL;
    if (len > GRONFELD_CIPHER_D70_MAX_TEXT) return GRONFELD_CIPHER_D70_ERR_BOUNDS;
    if (cipher->klen < 1U || cipher->klen > GRONFELD_CIPHER_D70_MAX_KEY) return GRONFELD_CIPHER_D70_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int x = gronfeld_letter_d70(in[i]);
        if (x < 0) return GRONFELD_CIPHER_D70_ERR_INVALID;
        int shift = (int)cipher->shifts[i % cipher->klen];
        int y = decrypt ? (x - shift) : (x + shift);
        y %= 26;
        if (y < 0) y += 26;
        out[i] = (char)('A' + y);
    }
    return GRONFELD_CIPHER_D70_OK;
}

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_init(gronfeld_cipher_d70_t* cipher, const char* digits, size_t klen) {
    if (cipher == NULL || digits == NULL) return GRONFELD_CIPHER_D70_ERR_NULL;
    if (klen < 1U || klen > GRONFELD_CIPHER_D70_MAX_KEY) return GRONFELD_CIPHER_D70_ERR_BOUNDS;
    for (size_t i = 0U; i < klen; ++i) {
        char c = digits[i];
        if (c < '0' || c > '9') return GRONFELD_CIPHER_D70_ERR_INVALID;
        cipher->shifts[i] = (uint8_t)(c - '0');
    }
    cipher->klen = klen;
    return GRONFELD_CIPHER_D70_OK;
}

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_encrypt(const gronfeld_cipher_d70_t* cipher, const char* in, size_t len, char* out) {
    return gronfeld_run_d70(cipher, in, len, out, 0);
}

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_decrypt(const gronfeld_cipher_d70_t* cipher, const char* in, size_t len, char* out) {
    return gronfeld_run_d70(cipher, in, len, out, 1);
}
