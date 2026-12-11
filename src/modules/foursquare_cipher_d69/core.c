#include "interface.h"
#include <math.h>
#include <string.h>

static char foursquare_norm_d69(char c) {
    if (c >= 'a' && c <= 'z') c = (char)(c - 'a' + 'A');
    if (c == 'J') c = 'I';
    return c;
}

static int foursquare_pos_d69(const char sq[25], char c) {
    char n = foursquare_norm_d69(c);
    for (int i = 0; i < 25; ++i) {
        if (sq[i] == n) return i;
    }
    return -1;
}

static int foursquare_fill_d69(char sq[25], const char* key, size_t klen) {
    bool used[26] = {false};
    size_t k = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        char c = foursquare_norm_d69(key[i]);
        if (c < 'A' || c > 'Z') return -1;
        int idx = (int)(c - 'A');
        if (!used[idx]) {
            used[idx] = true;
            sq[k++] = c;
        }
    }
    for (char c = 'A'; c <= 'Z'; ++c) {
        if (c == 'J') continue;
        int idx = (int)(c - 'A');
        if (!used[idx]) {
            used[idx] = true;
            sq[k++] = c;
        }
    }
    return (k == 25U) ? 0 : -1;
}

static void foursquare_plain_d69(char sq[25]) {
    size_t k = 0U;
    for (char c = 'A'; c <= 'Z'; ++c) {
        if (c != 'J') sq[k++] = c;
    }
}

foursquare_cipher_d69_err_t foursquare_cipher_d69_init(foursquare_cipher_d69_t* cipher, const char* key1, size_t k1len, const char* key2, size_t k2len) {
    if (cipher == NULL || key1 == NULL || key2 == NULL) return FOURSQUARE_CIPHER_D69_ERR_NULL;
    if (k1len < 1U || k1len > FOURSQUARE_CIPHER_D69_MAX_KEY) return FOURSQUARE_CIPHER_D69_ERR_BOUNDS;
    if (k2len < 1U || k2len > FOURSQUARE_CIPHER_D69_MAX_KEY) return FOURSQUARE_CIPHER_D69_ERR_BOUNDS;
    if (foursquare_fill_d69(cipher->right, key1, k1len) != 0) return FOURSQUARE_CIPHER_D69_ERR_INVALID;
    if (foursquare_fill_d69(cipher->left, key2, k2len) != 0) return FOURSQUARE_CIPHER_D69_ERR_INVALID;
    foursquare_plain_d69(cipher->plain);
    return FOURSQUARE_CIPHER_D69_OK;
}

foursquare_cipher_d69_err_t foursquare_cipher_d69_encrypt(const foursquare_cipher_d69_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return FOURSQUARE_CIPHER_D69_ERR_NULL;
    if (in == NULL && len != 0U) return FOURSQUARE_CIPHER_D69_ERR_NULL;
    if (len > FOURSQUARE_CIPHER_D69_MAX_TEXT) return FOURSQUARE_CIPHER_D69_ERR_BOUNDS;
    if ((len & 1U) != 0U) return FOURSQUARE_CIPHER_D69_ERR_INVALID;
    for (size_t i = 0U; i < len; i += 2U) {
        int p1 = foursquare_pos_d69(cipher->plain, in[i]);
        int p2 = foursquare_pos_d69(cipher->plain, in[i + 1U]);
        if (p1 < 0 || p2 < 0) return FOURSQUARE_CIPHER_D69_ERR_INVALID;
        int r1 = p1 / 5;
        int c1 = p1 % 5;
        int r2 = p2 / 5;
        int c2 = p2 % 5;
        out[i] = cipher->right[r1 * 5 + c2];
        out[i + 1U] = cipher->left[r2 * 5 + c1];
    }
    return FOURSQUARE_CIPHER_D69_OK;
}

foursquare_cipher_d69_err_t foursquare_cipher_d69_decrypt(const foursquare_cipher_d69_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return FOURSQUARE_CIPHER_D69_ERR_NULL;
    if (in == NULL && len != 0U) return FOURSQUARE_CIPHER_D69_ERR_NULL;
    if (len > FOURSQUARE_CIPHER_D69_MAX_TEXT) return FOURSQUARE_CIPHER_D69_ERR_BOUNDS;
    if ((len & 1U) != 0U) return FOURSQUARE_CIPHER_D69_ERR_INVALID;
    for (size_t i = 0U; i < len; i += 2U) {
        int q1 = foursquare_pos_d69(cipher->right, in[i]);
        int q2 = foursquare_pos_d69(cipher->left, in[i + 1U]);
        if (q1 < 0 || q2 < 0) return FOURSQUARE_CIPHER_D69_ERR_INVALID;
        int r1 = q1 / 5;
        int c2 = q1 % 5;
        int r2 = q2 / 5;
        int c1 = q2 % 5;
        out[i] = cipher->plain[r1 * 5 + c1];
        out[i + 1U] = cipher->plain[r2 * 5 + c2];
    }
    return FOURSQUARE_CIPHER_D69_OK;
}
