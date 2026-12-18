#include "interface.h"
#include <math.h>
#include <string.h>

static int trithemius_letter_d71(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

static trithemius_cipher_d71_err_t trithemius_run_d71(const trithemius_cipher_d71_t* cipher, const char* in, size_t len, char* out, int decrypt) {
    if (cipher == NULL || out == NULL) return TRITHEMIUS_CIPHER_D71_ERR_NULL;
    if (in == NULL && len != 0U) return TRITHEMIUS_CIPHER_D71_ERR_NULL;
    if (len > TRITHEMIUS_CIPHER_D71_MAX_TEXT) return TRITHEMIUS_CIPHER_D71_ERR_BOUNDS;
    if (cipher->start >= 26U) return TRITHEMIUS_CIPHER_D71_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int x = trithemius_letter_d71(in[i]);
        if (x < 0) return TRITHEMIUS_CIPHER_D71_ERR_INVALID;
        int shift = (int)cipher->start + (int)(i % 26U);
        if (shift >= 26) shift -= 26;
        int y = decrypt ? (x - shift) : (x + shift);
        y %= 26;
        if (y < 0) y += 26;
        out[i] = (char)('A' + y);
    }
    return TRITHEMIUS_CIPHER_D71_OK;
}

trithemius_cipher_d71_err_t trithemius_cipher_d71_init(trithemius_cipher_d71_t* cipher, uint8_t start) {
    if (cipher == NULL) return TRITHEMIUS_CIPHER_D71_ERR_NULL;
    if (start >= 26U) return TRITHEMIUS_CIPHER_D71_ERR_BOUNDS;
    cipher->start = start;
    return TRITHEMIUS_CIPHER_D71_OK;
}

trithemius_cipher_d71_err_t trithemius_cipher_d71_encrypt(const trithemius_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    return trithemius_run_d71(cipher, in, len, out, 0);
}

trithemius_cipher_d71_err_t trithemius_cipher_d71_decrypt(const trithemius_cipher_d71_t* cipher, const char* in, size_t len, char* out) {
    return trithemius_run_d71(cipher, in, len, out, 1);
}
