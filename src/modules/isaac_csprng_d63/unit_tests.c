#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(isaac_csprng_d63_validate_len(1) == ISAAC_CSPRNG_D63_OK);
    isaac_state_d63_t a;
    isaac_state_d63_t b;
    isaac_state_d63_t c;
    isaac_seed_d63(&a, 0x0123456789abcdefULL);
    isaac_seed_d63(&b, 0x0123456789abcdefULL);
    isaac_seed_d63(&c, 0xfedcba9876543210ULL);
    for (unsigned i = 0U; i < 64U; ++i) {
        assert(isaac_next_u32_d63(&a) == isaac_next_u32_d63(&b));
    }
    uint32_t first = isaac_next_u32_d63(&a);
    (void)isaac_next_u32_d63(&b);
    uint32_t other = isaac_next_u32_d63(&c);
    assert(first != other);
    uint8_t bytes[37];
    assert(isaac_bytes_d63(&a, bytes, sizeof bytes));
    uint8_t again[37];
    assert(isaac_bytes_d63(&b, again, sizeof again));
    assert(memcmp(bytes, again, sizeof bytes) == 0);
    assert(a.count <= ISAAC_WORDS_D63);
    assert(b.count <= ISAAC_WORDS_D63);
    uint64_t wide = isaac_next_u64_d63(&a);
    assert(isaac_next_u64_d63(&b) == wide);
    assert(isaac_bytes_d63(&a, NULL, 0U));
    assert(!isaac_bytes_d63(NULL, bytes, sizeof bytes));
    assert(isaac_csprng_d63_verify_guard(true) == ISAAC_CSPRNG_D63_OK);
    return 0;
}
