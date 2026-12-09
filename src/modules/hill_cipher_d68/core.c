#include "interface.h"
#include <math.h>
#include <string.h>

static int hill_mod_d68(int v) {
    v %= 26;
    if (v < 0) v += 26;
    return v;
}

static int hill_inv_d68(int a) {
    int r0 = 26;
    int r1 = hill_mod_d68(a);
    int t0 = 0;
    int t1 = 1;
    while (r1 != 0) {
        int q = r0 / r1;
        int tr = r0 - q * r1;
        r0 = r1;
        r1 = tr;
        int tt = t0 - q * t1;
        t0 = t1;
        t1 = tt;
    }
    if (r0 != 1) return -1;
    return hill_mod_d68(t0);
}

static hill_cipher_d68_err_t hill_run_d68(const hill_cipher_d68_key_t* key, const char* in, size_t len, char* out, int decrypt) {
    if (key == NULL || out == NULL) return HILL_CIPHER_D68_ERR_NULL;
    if (in == NULL && len != 0U) return HILL_CIPHER_D68_ERR_NULL;
    if (len > HILL_CIPHER_D68_MAX_TEXT) return HILL_CIPHER_D68_ERR_BOUNDS;
    if ((len & 1U) != 0U) return HILL_CIPHER_D68_ERR_INVALID;
    const int* mat = decrypt ? key->inv : key->m;
    for (size_t i = 0U; i < len; i += 2U) {
        int x0 = (int)(in[i] - 'A');
        int x1 = (int)(in[i + 1U] - 'A');
        if (x0 < 0 || x0 > 25 || x1 < 0 || x1 > 25) return HILL_CIPHER_D68_ERR_INVALID;
        int y0 = hill_mod_d68(mat[0] * x0 + mat[1] * x1);
        int y1 = hill_mod_d68(mat[2] * x0 + mat[3] * x1);
        out[i] = (char)('A' + y0);
        out[i + 1U] = (char)('A' + y1);
    }
    return HILL_CIPHER_D68_OK;
}

hill_cipher_d68_err_t hill_cipher_d68_init(hill_cipher_d68_key_t* key, int a, int b, int c, int d) {
    if (key == NULL) return HILL_CIPHER_D68_ERR_NULL;
    if (a < 0 || a > 25 || b < 0 || b > 25 || c < 0 || c > 25 || d < 0 || d > 25) return HILL_CIPHER_D68_ERR_BOUNDS;
    int det = hill_mod_d68(a * d - b * c);
    int det_inv = hill_inv_d68(det);
    if (det_inv < 0) return HILL_CIPHER_D68_ERR_INVALID;
    key->m[0] = a;
    key->m[1] = b;
    key->m[2] = c;
    key->m[3] = d;
    key->inv[0] = hill_mod_d68(det_inv * d);
    key->inv[1] = hill_mod_d68(det_inv * (-b));
    key->inv[2] = hill_mod_d68(det_inv * (-c));
    key->inv[3] = hill_mod_d68(det_inv * a);
    return HILL_CIPHER_D68_OK;
}

hill_cipher_d68_err_t hill_cipher_d68_encrypt(const hill_cipher_d68_key_t* key, const char* in, size_t len, char* out) {
    return hill_run_d68(key, in, len, out, 0);
}

hill_cipher_d68_err_t hill_cipher_d68_decrypt(const hill_cipher_d68_key_t* key, const char* in, size_t len, char* out) {
    return hill_run_d68(key, in, len, out, 1);
}
