#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(isaac_csprng_d63_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    isaac_state_d63_t st;
    isaac_seed_d63(&st, 0xdeadbeefcafef00dULL);
    uint8_t buf[1024];
    assert(isaac_bytes_d63(&st, buf, sizeof buf));
    uint32_t ones = 0U;
    for (size_t i = 0U; i < sizeof buf; ++i) {
        for (unsigned bit = 0U; bit < 8U; ++bit) ones += (uint32_t)((buf[i] >> bit) & 1U);
    }
    assert(ones > 3600U && ones < 4600U);
    bool varied = false;
    for (size_t i = 1U; i < sizeof buf; ++i) {
        if (buf[i] != buf[0]) varied = true;
    }
    assert(varied);
    isaac_state_d63_t twin;
    isaac_seed_d63(&twin, 0xdeadbeefcafef00dULL);
    uint8_t copy[1024];
    assert(isaac_bytes_d63(&twin, copy, sizeof copy));
    assert(memcmp(buf, copy, sizeof buf) == 0);
    isaac_state_d63_t alt;
    isaac_seed_d63(&alt, 0xdeadbeefcafef00eULL);
    uint8_t diff[1024];
    assert(isaac_bytes_d63(&alt, diff, sizeof diff));
    assert(memcmp(buf, diff, sizeof buf) != 0);
    for (size_t len = 0U; len <= 17U; ++len) {
        uint8_t one[17];
        uint8_t two[17];
        isaac_state_d63_t s1;
        isaac_state_d63_t s2;
        isaac_seed_d63(&s1, 4242ULL + len);
        isaac_seed_d63(&s2, 4242ULL + len);
        assert(isaac_bytes_d63(&s1, one, len));
        assert(isaac_bytes_d63(&s2, two, len));
        assert(memcmp(one, two, len) == 0);
    }
    return 0;
}
