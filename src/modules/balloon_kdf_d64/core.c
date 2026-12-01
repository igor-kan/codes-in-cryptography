#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <string.h>

static uint64_t balloon_mix_d64(uint64_t z) {
    z += 0x9e3779b97f4a7c15ULL;
    z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
    z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
    return z ^ (z >> 31);
}

static void balloon_hash_init_d64(balloon_hash_d64_t* h) {
    h->state[0] = 0x243f6a8885a308d3ULL;
    h->state[1] = 0x13198a2e03707344ULL;
    h->state[2] = 0xa4093822299f31d0ULL;
    h->state[3] = 0x082efa98ec4e6c89ULL;
    h->length = 0ULL;
}

static void balloon_hash_absorb_d64(balloon_hash_d64_t* h, const uint8_t* data, size_t len) {
    for (size_t i = 0U; i < len; ++i) {
        unsigned slot = (unsigned)((h->length + (uint64_t)i) & 3ULL);
        h->state[slot] = balloon_mix_d64(h->state[slot] ^ (uint64_t)data[i]);
    }
    h->length += (uint64_t)len;
}

static void balloon_hash_final_d64(balloon_hash_d64_t* h, uint8_t out[BALLOON_DIGEST_D64]) {
    uint64_t extra = balloon_mix_d64(h->length ^ 0x9e3779b97f4a7c15ULL);
    for (unsigned i = 0U; i < 4U; ++i) {
        h->state[i] = balloon_mix_d64(h->state[i] ^ extra ^ (uint64_t)(i * 0x100000001b3ULL));
    }
    for (unsigned i = 0U; i < 4U; ++i) {
        uint64_t v = h->state[i];
        for (unsigned b = 0U; b < 8U; ++b) out[8U * i + b] = (uint8_t)((v >> (8U * b)) & 0xffU);
    }
}

static void balloon_hash_parts_d64(const uint8_t* a, size_t na, const uint8_t* b, size_t nb, const uint8_t* c, size_t nc, uint8_t out[BALLOON_DIGEST_D64]) {
    balloon_hash_d64_t h;
    balloon_hash_init_d64(&h);
    if (a != NULL) balloon_hash_absorb_d64(&h, a, na);
    if (b != NULL) balloon_hash_absorb_d64(&h, b, nb);
    if (c != NULL) balloon_hash_absorb_d64(&h, c, nc);
    balloon_hash_final_d64(&h, out);
}

static void balloon_put_le32_d64(uint8_t* p, uint32_t v) {
    p[0] = (uint8_t)(v & 0xffU);
    p[1] = (uint8_t)((v >> 8) & 0xffU);
    p[2] = (uint8_t)((v >> 16) & 0xffU);
    p[3] = (uint8_t)((v >> 24) & 0xffU);
}

uint32_t balloon_scratch_words_d64(void) {
    return (uint32_t)(BALLOON_SCOST_D64 * (BALLOON_DIGEST_D64 / 8U));
}

void balloon_kdf_d64(const uint8_t* password, size_t plen, const uint8_t* salt, size_t slen, uint8_t out[BALLOON_DIGEST_D64]) {
    if (password == NULL || salt == NULL || out == NULL) return;
    uint8_t buffer[BALLOON_SCOST_D64][BALLOON_DIGEST_D64];
    uint8_t ctr[8];
    uint32_t counter = 0U;
    uint8_t idx_hash[BALLOON_DIGEST_D64];
    uint8_t step_hash[BALLOON_DIGEST_D64];
    balloon_put_le32_d64(ctr, counter);
    balloon_put_le32_d64(ctr + 4, 0U);
    balloon_hash_parts_d64(ctr, 8U, password, plen, salt, slen, buffer[0]);
    counter += 1U;
    for (unsigned m = 1U; m < BALLOON_SCOST_D64; ++m) {
        balloon_put_le32_d64(ctr, counter);
        balloon_put_le32_d64(ctr + 4, 0U);
        balloon_hash_parts_d64(ctr, 8U, buffer[m - 1U], BALLOON_DIGEST_D64, NULL, 0U, buffer[m]);
        counter += 1U;
    }
    for (unsigned t = 0U; t < BALLOON_TCOST_D64; ++t) {
        for (unsigned m = 0U; m < BALLOON_SCOST_D64; ++m) {
            unsigned prev = (m + BALLOON_SCOST_D64 - 1U) % BALLOON_SCOST_D64;
            uint8_t meta[16];
            balloon_put_le32_d64(meta, counter);
            balloon_put_le32_d64(meta + 4, (uint32_t)t);
            balloon_put_le32_d64(meta + 8, (uint32_t)m);
            balloon_put_le32_d64(meta + 12, 0x5a000000U);
            balloon_hash_parts_d64(meta, 16U, buffer[prev], BALLOON_DIGEST_D64, buffer[m], BALLOON_DIGEST_D64, buffer[m]);
            counter += 1U;
            for (unsigned d = 0U; d < BALLOON_DELTA_D64; ++d) {
                uint8_t pick[16];
                balloon_put_le32_d64(pick, counter);
                balloon_put_le32_d64(pick + 4, (uint32_t)salt[0]);
                balloon_put_le32_d64(pick + 8, (uint32_t)t * 131U + (uint32_t)m);
                balloon_put_le32_d64(pick + 12, (uint32_t)d * 257U);
                balloon_hash_parts_d64(pick, 16U, salt, slen, NULL, 0U, idx_hash);
                uint64_t idx = 0U;
                for (unsigned b = 0U; b < 8U; ++b) idx |= (uint64_t)idx_hash[b] << (8U * b);
                unsigned target = (unsigned)(idx % (uint64_t)BALLOON_SCOST_D64);
                balloon_hash_parts_d64(buffer[m], BALLOON_DIGEST_D64, buffer[target], BALLOON_DIGEST_D64, NULL, 0U, step_hash);
                memcpy(buffer[m], step_hash, BALLOON_DIGEST_D64);
                counter += 1U;
            }
        }
    }
    memcpy(out, buffer[BALLOON_SCOST_D64 - 1U], BALLOON_DIGEST_D64);
}
