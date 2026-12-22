#include "interface.h"
#include <math.h>
#include <string.h>

static int two_square_letter_d72(char c) {
    int raw;
    if (c >= 'A' && c <= 'Z') raw = (int)(c - 'A');
    else if (c >= 'a' && c <= 'z') raw = (int)(c - 'a');
    else return -1;
    if (raw == 9) return 8;
    if (raw > 9) return raw - 1;
    return raw;
}

static char two_square_char_d72(int v) {
    int raw = (v < 9) ? v : v + 1;
    return (char)('A' + raw);
}

static two_square_cipher_d72_err_t two_square_build_d72(uint8_t* sq, uint8_t* pos, const char* key, size_t klen) {
    uint8_t seen[25] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = two_square_letter_d72(key[i]);
        if (v < 0) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            sq[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 25; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            sq[count++] = (uint8_t)v;
        }
    }
    if (count != 25U) return TWO_SQUARE_CIPHER_D72_ERR_INVARIANT;
    for (size_t i = 0U; i < 25U; ++i) pos[sq[i]] = (uint8_t)i;
    return TWO_SQUARE_CIPHER_D72_OK;
}

two_square_cipher_d72_err_t two_square_cipher_d72_init(two_square_cipher_d72_t* cipher, const char* key1, size_t klen1, const char* key2, size_t klen2) {
    if (cipher == NULL || key1 == NULL || key2 == NULL) return TWO_SQUARE_CIPHER_D72_ERR_NULL;
    cipher->ready = 0U;
    if (klen1 > TWO_SQUARE_CIPHER_D72_MAX_KEY || klen2 > TWO_SQUARE_CIPHER_D72_MAX_KEY) return TWO_SQUARE_CIPHER_D72_ERR_BOUNDS;
    two_square_cipher_d72_err_t e1 = two_square_build_d72(cipher->sq1, cipher->pos1, key1, klen1);
    if (e1 != TWO_SQUARE_CIPHER_D72_OK) return e1;
    two_square_cipher_d72_err_t e2 = two_square_build_d72(cipher->sq2, cipher->pos2, key2, klen2);
    if (e2 != TWO_SQUARE_CIPHER_D72_OK) return e2;
    cipher->ready = 1U;
    return TWO_SQUARE_CIPHER_D72_OK;
}

two_square_cipher_d72_err_t two_square_cipher_d72_encrypt(const two_square_cipher_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return TWO_SQUARE_CIPHER_D72_ERR_NULL;
    if (in == NULL && len != 0U) return TWO_SQUARE_CIPHER_D72_ERR_NULL;
    if (cipher->ready != 1U) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    if (len > TWO_SQUARE_CIPHER_D72_MAX_TEXT) return TWO_SQUARE_CIPHER_D72_ERR_BOUNDS;
    if (len % 2U != 0U) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        if (two_square_letter_d72(in[i]) < 0) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    }
    for (size_t i = 0U; i < len; i += 2U) {
        int v1 = two_square_letter_d72(in[i]);
        int v2 = two_square_letter_d72(in[i + 1U]);
        int p1 = (int)cipher->pos1[v1];
        int p2 = (int)cipher->pos2[v2];
        int r1 = p1 / 5;
        int c1 = p1 % 5;
        int r2 = p2 / 5;
        int c2 = p2 % 5;
        int out1 = (int)cipher->sq1[r1 * 5 + c2];
        int out2 = (int)cipher->sq2[r2 * 5 + c1];
        out[i] = two_square_char_d72(out1);
        out[i + 1U] = two_square_char_d72(out2);
    }
    return TWO_SQUARE_CIPHER_D72_OK;
}

two_square_cipher_d72_err_t two_square_cipher_d72_decrypt(const two_square_cipher_d72_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return TWO_SQUARE_CIPHER_D72_ERR_NULL;
    if (in == NULL && len != 0U) return TWO_SQUARE_CIPHER_D72_ERR_NULL;
    if (cipher->ready != 1U) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    if (len > TWO_SQUARE_CIPHER_D72_MAX_TEXT) return TWO_SQUARE_CIPHER_D72_ERR_BOUNDS;
    if (len % 2U != 0U) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    for (size_t i = 0U; i < len; ++i) {
        if (two_square_letter_d72(in[i]) < 0) return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    }
    for (size_t i = 0U; i < len; i += 2U) {
        int x = two_square_letter_d72(in[i]);
        int y = two_square_letter_d72(in[i + 1U]);
        int px = (int)cipher->pos1[x];
        int py = (int)cipher->pos2[y];
        int r1 = px / 5;
        int c2 = px % 5;
        int r2 = py / 5;
        int c1 = py % 5;
        int p1 = (int)cipher->sq1[r1 * 5 + c1];
        int p2 = (int)cipher->sq2[r2 * 5 + c2];
        out[i] = two_square_char_d72(p1);
        out[i + 1U] = two_square_char_d72(p2);
    }
    return TWO_SQUARE_CIPHER_D72_OK;
}
