#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(a5_1_lfsr_d62_validate_len(1) == A5_1_LFSR_D62_OK);
    a5_1_state_d62_t a;
    a5_1_state_d62_t b;
    a5_1_state_d62_t c;
    a5_1_init_d62(&a, 0x123456789abcdef0ULL, 0x012345U);
    a5_1_init_d62(&b, 0x123456789abcdef0ULL, 0x012345U);
    a5_1_init_d62(&c, 0x123456789abcdef0ULL, 0x012346U);
    uint64_t ka = 0ULL;
    uint64_t kb = 0ULL;
    uint64_t kc = 0ULL;
    for (unsigned i = 0U; i < 64U; ++i) {
        ka = (ka << 1) | a5_1_next_bit_d62(&a);
        kb = (kb << 1) | a5_1_next_bit_d62(&b);
        kc = (kc << 1) | a5_1_next_bit_d62(&c);
    }
    assert(ka == kb);
    assert(ka != kc);
    uint8_t pt[8] = {0x00U, 0xffU, 0x10U, 0x20U, 0x30U, 0x40U, 0x50U, 0x60U};
    uint8_t ct[8];
    uint8_t rt[8];
    a5_1_encrypt_d62(0x123456789abcdef0ULL, 0x012345U, pt, ct, 8U);
    assert(memcmp(pt, ct, 8U) != 0);
    a5_1_encrypt_d62(0x123456789abcdef0ULL, 0x012345U, ct, rt, 8U);
    assert(memcmp(pt, rt, 8U) == 0);
    assert(a.r1 < (1U << A5_1_R1_BITS));
    assert(a.r2 < (1U << A5_1_R2_BITS));
    assert(a.r3 < (1U << A5_1_R3_BITS));
    assert(a5_1_lfsr_d62_verify_guard(true) == A5_1_LFSR_D62_OK);
    return 0;
}
