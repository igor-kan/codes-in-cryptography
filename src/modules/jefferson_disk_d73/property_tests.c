#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    uint64_t _pa[2] = {11ULL, 22ULL}, _pb[2] = {33ULL, 44ULL};
    assert(jefferson_disk_d73_parallel_fold_pair(_pa, 2, _pb, 2) != 0ULL);
    const char* keys[3] = {"", "KEY", "ZYXWVUT"};
    const size_t disks[3] = {1U, 2U, 5U};
    const size_t offsets[3] = {1U, 3U, 11U};
    for (size_t t = 0U; t < 3U; ++t) {
        jefferson_disk_d73_t cipher;
        size_t kl = 0U;
        while (keys[t][kl] != (char)0) kl += 1U;
        assert(jefferson_disk_d73_init(&cipher, keys[t], kl, disks[t], offsets[t]) == JEFFERSON_DISK_D73_OK);
        for (size_t len = 1U; len <= 64U; len += 5U) {
            char src[72];
            char enc[72];
            char dec[72];
            for (size_t i = 0U; i < len; ++i) src[i] = (char)('A' + (char)((t * 7U + i * 5U) % 26U));
            assert(jefferson_disk_d73_encrypt(&cipher, src, len, enc) == JEFFERSON_DISK_D73_OK);
            assert(jefferson_disk_d73_decrypt(&cipher, enc, len, dec) == JEFFERSON_DISK_D73_OK);
            assert(memcmp(src, dec, len) == 0);
        }
    }
    return 0;
}
