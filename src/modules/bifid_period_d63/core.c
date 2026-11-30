#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <math.h>
#include <string.h>

static char bifid_upper_d63(char c) {
    if (c >= 'a' && c <= 'z') return (char)(c - 'a' + 'A');
    return c;
}

static bool bifid_alpha_d63(char c) {
    return (c >= 'A' && c <= 'Z') || (c >= 'a' && c <= 'z');
}

static int bifid_pos_d63(const char grid[25], char c) {
    for (int i = 0; i < 25; ++i) {
        if (grid[i] == c) return i;
    }
    return -1;
}

int bifid_grid_pos_d63(const char grid[25], char c) {
    if (grid == NULL) return -1;
    return bifid_pos_d63(grid, c);
}

bool bifid_set_key_d63(bifid_square_d63_t* sq, const char* keyword) {
    if (sq == NULL || keyword == NULL) return false;
    for (const char* p = keyword; *p != '\0'; ++p) {
        if (!bifid_alpha_d63(*p)) return false;
    }
    bool seen[26];
    memset(seen, 0, sizeof seen);
    int n = 0;
    for (const char* p = keyword; *p != '\0'; ++p) {
        char c = bifid_upper_d63(*p);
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

size_t bifid_normalize_d63(const char* text, char* out, size_t cap) {
    if (text == NULL) return 0U;
    size_t n = 0U;
    for (const char* p = text; *p != '\0'; ++p) {
        if (!bifid_alpha_d63(*p)) continue;
        char c = bifid_upper_d63(*p);
        if (c == 'J') c = 'I';
        if (n < cap) out[n] = c;
        n += 1U;
    }
    return n;
}

static bool bifid_prepare_d63(const char* text, size_t len, char* out) {
    if (text == NULL) return false;
    for (size_t i = 0U; i < len; ++i) {
        if (!bifid_alpha_d63(text[i])) return false;
        char c = bifid_upper_d63(text[i]);
        if (c == 'J') c = 'I';
        out[i] = c;
    }
    return true;
}

bool bifid_encrypt_d63(const bifid_square_d63_t* sq, const char* text, size_t len, size_t period, char* out, size_t cap) {
    if (sq == NULL || text == NULL || out == NULL || period == 0U || period > BIFID_MAX_BLOCK_D63) return false;
    if (len > 512U || len > cap) return false;
    char work[512];
    if (!bifid_prepare_d63(text, len, work)) return false;
    size_t base = 0U;
    while (base < len) {
        size_t block = len - base;
        if (block > period) block = period;
        uint8_t seq[2U * BIFID_MAX_BLOCK_D63];
        for (size_t i = 0U; i < block; ++i) {
            int pos = bifid_pos_d63(sq->grid, work[base + i]);
            if (pos < 0) return false;
            seq[i] = (uint8_t)(pos / 5 + 1);
            seq[block + i] = (uint8_t)(pos % 5 + 1);
        }
        for (size_t i = 0U; i < block; ++i) {
            uint8_t r = seq[2U * i];
            uint8_t c = seq[2U * i + 1U];
            out[base + i] = sq->grid[(size_t)(r - 1U) * 5U + (size_t)(c - 1U)];
        }
        base += block;
    }
    return true;
}

bool bifid_decrypt_d63(const bifid_square_d63_t* sq, const char* text, size_t len, size_t period, char* out, size_t cap) {
    if (sq == NULL || text == NULL || out == NULL || period == 0U || period > BIFID_MAX_BLOCK_D63) return false;
    if (len > 512U || len > cap) return false;
    char work[512];
    if (!bifid_prepare_d63(text, len, work)) return false;
    size_t base = 0U;
    while (base < len) {
        size_t block = len - base;
        if (block > period) block = period;
        uint8_t seq[2U * BIFID_MAX_BLOCK_D63];
        for (size_t i = 0U; i < block; ++i) {
            int pos = bifid_pos_d63(sq->grid, work[base + i]);
            if (pos < 0) return false;
            seq[2U * i] = (uint8_t)(pos / 5 + 1);
            seq[2U * i + 1U] = (uint8_t)(pos % 5 + 1);
        }
        for (size_t i = 0U; i < block; ++i) {
            uint8_t r = seq[i];
            uint8_t c = seq[block + i];
            out[base + i] = sq->grid[(size_t)(r - 1U) * 5U + (size_t)(c - 1U)];
        }
        base += block;
    }
    return true;
}
