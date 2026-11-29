#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(xxtea_block_d62_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    uint32_t key[4] = {0x0badc0deU, 0x13572468U, 0xdeadbeefU, 0xcafebabeU};
    for (size_t n = 2U; n <= 10U; ++n) {
        uint32_t v[10];
        uint32_t seed = 12345U + (uint32_t)n;
        for (size_t i = 0U; i < n; ++i) {
            seed = seed * 1664525U + 1013904223U;
            v[i] = seed;
        }
        uint32_t orig[10];
        memcpy(orig, v, n * sizeof(uint32_t));
        assert(xxtea_encrypt_d62(v, n, key));
        uint32_t enc[10];
        memcpy(enc, v, n * sizeof(uint32_t));
        assert(xxtea_decrypt_d62(v, n, key));
        assert(memcmp(v, orig, n * sizeof(uint32_t)) == 0);
        uint32_t k2[4] = {key[0] ^ 1U, key[1], key[2], key[3]};
        memcpy(v, orig, n * sizeof(uint32_t));
        assert(xxtea_encrypt_d62(v, n, k2));
        bool same = true;
        for (size_t i = 0U; i < n; ++i) {
            if (v[i] != enc[i]) same = false;
        }
        assert(!same);
    }
    return 0;
}
