#include "interface.h"
#include <math.h>
#include <string.h>

static int jefferson_letter_d73(char c) {
    if (c >= 'A' && c <= 'Z') return (int)(c - 'A');
    if (c >= 'a' && c <= 'z') return (int)(c - 'a');
    return -1;
}

jefferson_disk_d73_err_t jefferson_disk_d73_init(jefferson_disk_d73_t* cipher, const char* key, size_t klen, size_t ndisks, size_t offset) {
    if (cipher == NULL || key == NULL) return JEFFERSON_DISK_D73_ERR_NULL;
    cipher->ready = 0U;
    if (klen > JEFFERSON_DISK_D73_MAX_KEY) return JEFFERSON_DISK_D73_ERR_BOUNDS;
    if (ndisks < 1U || ndisks > JEFFERSON_DISK_D73_MAX_DISKS) return JEFFERSON_DISK_D73_ERR_BOUNDS;
    if (offset < 1U || offset > 25U) return JEFFERSON_DISK_D73_ERR_BOUNDS;
    uint8_t seen[26] = {0U};
    size_t count = 0U;
    for (size_t i = 0U; i < klen; ++i) {
        int v = jefferson_letter_d73(key[i]);
        if (v < 0) return JEFFERSON_DISK_D73_ERR_INVALID;
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->base[count++] = (uint8_t)v;
        }
    }
    for (int v = 0; v < 26; ++v) {
        if (seen[v] == 0U) {
            seen[v] = 1U;
            cipher->base[count++] = (uint8_t)v;
        }
    }
    if (count != 26U) return JEFFERSON_DISK_D73_ERR_INVARIANT;
    cipher->ndisks = ndisks;
    cipher->offset = offset;
    cipher->ready = 1U;
    return JEFFERSON_DISK_D73_OK;
}

jefferson_disk_d73_err_t jefferson_disk_d73_encrypt(const jefferson_disk_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return JEFFERSON_DISK_D73_ERR_NULL;
    if (in == NULL && len != 0U) return JEFFERSON_DISK_D73_ERR_NULL;
    if (cipher->ready != 1U) return JEFFERSON_DISK_D73_ERR_INVALID;
    if (len > JEFFERSON_DISK_D73_MAX_TEXT) return JEFFERSON_DISK_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int p = jefferson_letter_d73(in[i]);
        if (p < 0) return JEFFERSON_DISK_D73_ERR_INVALID;
        size_t disk = i % cipher->ndisks;
        size_t block = i / cipher->ndisks;
        size_t shift = (disk + block + cipher->offset) % 26U;
        out[i] = (char)('A' + (int)cipher->base[((size_t)p + shift) % 26U]);
    }
    return JEFFERSON_DISK_D73_OK;
}

jefferson_disk_d73_err_t jefferson_disk_d73_decrypt(const jefferson_disk_d73_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return JEFFERSON_DISK_D73_ERR_NULL;
    if (in == NULL && len != 0U) return JEFFERSON_DISK_D73_ERR_NULL;
    if (cipher->ready != 1U) return JEFFERSON_DISK_D73_ERR_INVALID;
    if (len > JEFFERSON_DISK_D73_MAX_TEXT) return JEFFERSON_DISK_D73_ERR_BOUNDS;
    for (size_t i = 0U; i < len; ++i) {
        int c = jefferson_letter_d73(in[i]);
        if (c < 0) return JEFFERSON_DISK_D73_ERR_INVALID;
        int found = -1;
        for (int j = 0; j < 26; ++j) {
            if ((int)cipher->base[j] == c) { found = j; break; }
        }
        if (found < 0) return JEFFERSON_DISK_D73_ERR_INVARIANT;
        size_t disk = i % cipher->ndisks;
        size_t block = i / cipher->ndisks;
        size_t shift = (disk + block + cipher->offset) % 26U;
        size_t p = ((size_t)found + 26U - shift) % 26U;
        out[i] = (char)('A' + (int)p);
    }
    return JEFFERSON_DISK_D73_OK;
}
