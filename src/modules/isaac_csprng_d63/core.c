#include "interface.h"
#include <math.h>
#include <string.h>

#include "interface.h"
#include <math.h>
#include <string.h>


static void isaac_generate(isaac_state_d63_t* st) {
    uint32_t a = st->aa;
    uint32_t b = st->bb + st->cc + 1U;
    st->cc = st->cc + 1U;
    for (size_t i = 0U; i < ISAAC_WORDS_D63; ++i) {
        uint32_t x = st->mm[i];
        switch (i & 3U) {
            case 0U: a ^= a << 13; break;
            case 1U: a ^= a >> 6; break;
            case 2U: a ^= a << 2; break;
            default: a ^= a >> 16; break;
        }
        a += st->mm[(i + 128U) & 255U];
        uint32_t y = st->mm[(x >> 2) & 255U] + a + b;
        st->mm[i] = y;
        b = st->mm[(y >> 10) & 255U] + x;
        st->rsl[i] = b;
    }
    st->aa = a;
    st->bb = b;
    st->count = ISAAC_WORDS_D63;
}

void isaac_seed_d63(isaac_state_d63_t* st, uint64_t seed) {
    if (st == NULL) return;
    uint64_t s = seed ^ 0x9e3779b97f4a7c15ULL;
    for (size_t i = 0U; i < ISAAC_WORDS_D63; ++i) {
        s += 0x9e3779b97f4a7c15ULL;
        uint64_t z = s;
        z = (z ^ (z >> 30)) * 0xbf58476d1ce4e5b9ULL;
        z = (z ^ (z >> 27)) * 0x94d049bb133111ebULL;
        z ^= z >> 31;
        st->mm[i] = (uint32_t)(z >> 32) ^ (uint32_t)z;
        st->rsl[i] = 0U;
    }
    st->aa = 0U;
    st->bb = 0U;
    st->cc = 0U;
    st->count = 0U;
    isaac_generate(st);
    isaac_generate(st);
    for (size_t i = 0U; i < ISAAC_WORDS_D63; ++i) {
        st->mm[i] += st->rsl[i];
    }
    isaac_generate(st);
}

uint32_t isaac_next_u32_d63(isaac_state_d63_t* st) {
    if (st == NULL) return 0U;
    if (st->count == 0U) isaac_generate(st);
    st->count -= 1U;
    return st->rsl[st->count];
}

uint64_t isaac_next_u64_d63(isaac_state_d63_t* st) {
    if (st == NULL) return 0ULL;
    uint64_t hi = (uint64_t)isaac_next_u32_d63(st);
    uint64_t lo = (uint64_t)isaac_next_u32_d63(st);
    return (hi << 32) | lo;
}

bool isaac_bytes_d63(isaac_state_d63_t* st, uint8_t* out, size_t len) {
    if (st == NULL || (out == NULL && len != 0U)) return false;
    size_t i = 0U;
    while (i < len) {
        uint32_t word = isaac_next_u32_d63(st);
        size_t take = len - i;
        if (take > 4U) take = 4U;
        for (size_t j = 0U; j < take; ++j) {
            out[i + j] = (uint8_t)((word >> (8U * j)) & 0xffU);
        }
        i += take;
    }
    return true;
}
