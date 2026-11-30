#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <math.h>
#include <string.h>

static char pf_upper_d63(char c) {
    if (c >= 'a' && c <= 'z') return (char)(c - 'a' + 'A');
    return c;
}

static bool pf_alpha_d63(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static char pf_filler_d63(char a) {
    return a == 'X' ? 'Q' : 'X';
}

static int pf_pos_d63(const char grid[25], char c) {
    for (int i = 0; i < 25; ++i) {
        if (grid[i] == c) return i;
    }
    return -1;
}

int playfair_grid_pos_d63(const char grid[25], char c) {
    if (grid == NULL) return -1;
    return pf_pos_d63(grid, c);
}

bool playfair_set_key_d63(playfair_square_d63_t* sq, const char* keyword) {
    if (sq == NULL || keyword == NULL) return false;
    for (const char* p = keyword; *p != '\0'; ++p) {
        if (!pf_alpha_d63(*p)) return false;
    }
    bool seen[26];
    memset(seen, 0, sizeof seen);
    int n = 0;
    for (const char* p = keyword; *p != '\0'; ++p) {
        char c = pf_upper_d63(*p);
        if (c == 'J') c = 'I';
        int idx = c - 'A';
        if (!seen[idx]) {
            seen[idx] = true;
            sq->grid[n++] = c;
        }
    }
    for (int idx = 0; idx < 26; ++idx) {
        char c = (char)('A' + idx);
        if (c == 'J') continue;
        if (!seen[idx]) sq->grid[n++] = c;
    }
    return n == 25;
}

size_t playfair_normalize_d63(const char* text, char* out, size_t cap) {
    if (text == NULL) return 0U;
    size_t n = 0U;
    for (const char* p = text; *p != '\0'; ++p) {
        if (!pf_alpha_d63(*p)) continue;
        char c = pf_upper_d63(*p);
        if (c == 'J') c = 'I';
        if (n < cap) out[n] = c;
        n += 1U;
    }
    return n;
}

static void pf_transform_pair_d63(const char grid[25], char a, char b, char* oa, char* ob, int direction) {
    int pa = pf_pos_d63(grid, a);
    int pb = pf_pos_d63(grid, b);
    int ra = pa / 5;
    int ca = pa % 5;
    int rb = pb / 5;
    int cb = pb % 5;
    if (ra == rb) {
        *oa = grid[ra * 5 + (ca + direction + 5) % 5];
        *ob = grid[rb * 5 + (cb + direction + 5) % 5];
    } else if (ca == cb) {
        *oa = grid[((ra + direction + 5) % 5) * 5 + ca];
        *ob = grid[((rb + direction + 5) % 5) * 5 + cb];
    } else {
        *oa = grid[ra * 5 + cb];
        *ob = grid[rb * 5 + ca];
    }
}

bool playfair_encrypt_d63(const playfair_square_d63_t* sq, const char* plain, char* out, size_t cap, size_t* out_len) {
    if (sq == NULL || plain == NULL || out == NULL || out_len == NULL) return false;
    char norm[512];
    size_t n = playfair_normalize_d63(plain, norm, sizeof norm);
    if (n > sizeof norm) return false;
    char pad[1024];
    size_t m = 0U;
    size_t i = 0U;
    while (i < n) {
        char a = norm[i];
        if (i + 1U >= n) {
            pad[m] = a;
            pad[m + 1U] = pf_filler_d63(a);
            m += 2U;
            break;
        }
        char b = norm[i + 1U];
        if (a == b) {
            pad[m] = a;
            pad[m + 1U] = pf_filler_d63(a);
            m += 2U;
            i += 1U;
        } else {
            pad[m] = a;
            pad[m + 1U] = b;
            m += 2U;
            i += 2U;
        }
    }
    if (m > cap) return false;
    for (size_t k = 0U; k < m; k += 2U) {
        pf_transform_pair_d63(sq->grid, pad[k], pad[k + 1U], &out[k], &out[k + 1U], 1);
    }
    if (m < cap) out[m] = '\0';
    *out_len = m;
    return true;
}

bool playfair_decrypt_d63(const playfair_square_d63_t* sq, const char* cipher, size_t cipher_len, char* out, size_t cap, size_t* out_len) {
    if (sq == NULL || cipher == NULL || out == NULL || out_len == NULL) return false;
    if ((cipher_len & 1U) != 0U) return false;
    if (cipher_len > cap) return false;
    for (size_t k = 0U; k < cipher_len; k += 2U) {
        char a = pf_upper_d63(cipher[k]);
        char b = pf_upper_d63(cipher[k + 1U]);
        if (a == 'J') a = 'I';
        if (b == 'J') b = 'I';
        int pa = pf_pos_d63(sq->grid, a);
        int pb = pf_pos_d63(sq->grid, b);
        if (pa < 0 || pb < 0) return false;
        pf_transform_pair_d63(sq->grid, a, b, &out[k], &out[k + 1U], -1);
    }
    if (cipher_len < cap) out[cipher_len] = '\0';
    *out_len = cipher_len;
    return true;
}
