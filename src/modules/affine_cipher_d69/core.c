#include "interface.h"
#include <math.h>
#include <string.h>

static int affine_mod26_d69(int v) {
    v %= 26;
    if (v < 0) v += 26;
    return v;
}

static int affine_inverse_d69(int a) {
    int v = affine_mod26_d69(a);
    for (int i = 1; i < 26; ++i) {
        if ((v * i) % 26 == 1) return i;
    }
    return -1;
}

static affine_cipher_d69_err_t affine_run_d69(const affine_cipher_d69_key_t* key, const char* in, size_t len, char* out, int encrypt) {
    if (key == NULL || out == NULL) return AFFINE_CIPHER_D69_ERR_NULL;
    if (in == NULL && len != 0U) return AFFINE_CIPHER_D69_ERR_NULL;
    if (len > AFFINE_CIPHER_D69_MAX_TEXT) return AFFINE_CIPHER_D69_ERR_BOUNDS;
    if (key->a <= 0 || key->a >= 26 || key->inv <= 0 || key->inv >= 26) return AFFINE_CIPHER_D69_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        int x = -1;
        if (in[i] >= 'A' && in[i] <= 'Z') x = (int)(in[i] - 'A');
        else if (in[i] >= 'a' && in[i] <= 'z') x = (int)(in[i] - 'a');
        if (x < 0) return AFFINE_CIPHER_D69_ERR_INVALID;
        int y = encrypt ? affine_mod26_d69(key->a * x + key->b)
                        : affine_mod26_d69(key->inv * (x - key->b));
        out[i] = (char)('A' + y);
    }
    return AFFINE_CIPHER_D69_OK;
}

affine_cipher_d69_err_t affine_cipher_d69_init(affine_cipher_d69_key_t* key, int a, int b) {
    if (key == NULL) return AFFINE_CIPHER_D69_ERR_NULL;
    if (a < 0 || a >= 26 || b < 0 || b >= 26) return AFFINE_CIPHER_D69_ERR_BOUNDS;
    int inv = affine_inverse_d69(a);
    if (inv < 0) return AFFINE_CIPHER_D69_ERR_INVALID;
    key->a = a;
    key->b = b;
    key->inv = inv;
    return AFFINE_CIPHER_D69_OK;
}

affine_cipher_d69_err_t affine_cipher_d69_encrypt(const affine_cipher_d69_key_t* key, const char* in, size_t len, char* out) {
    return affine_run_d69(key, in, len, out, 1);
}

affine_cipher_d69_err_t affine_cipher_d69_decrypt(const affine_cipher_d69_key_t* key, const char* in, size_t len, char* out) {
    return affine_run_d69(key, in, len, out, 0);
}
