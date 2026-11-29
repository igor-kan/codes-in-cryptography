#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(xxtea_block_d62_validate_len(1) == XXTEA_BLOCK_D62_OK);
    uint32_t key[4] = {0x01234567U, 0x89abcdefU, 0xfedcba98U, 0x76543210U};
    uint32_t v[6] = {1U, 2U, 3U, 4U, 5U, 6U};
    uint32_t orig[6];
    memcpy(orig, v, sizeof v);
    assert(xxtea_encrypt_d62(v, 6U, key));
    assert(memcmp(orig, v, sizeof v) != 0);
    uint32_t again[6];
    memcpy(again, orig, sizeof again);
    assert(xxtea_encrypt_d62(again, 6U, key));
    assert(memcmp(again, v, sizeof v) == 0);
    assert(xxtea_decrypt_d62(v, 6U, key));
    assert(memcmp(orig, v, sizeof v) == 0);
    assert(!xxtea_encrypt_d62(v, 1U, key));
    assert(!xxtea_decrypt_d62(NULL, 2U, key));
    uint32_t kb[4] = {0x11111111U, 0x22222222U, 0x33333333U, 0x44444444U};
    uint32_t w[6];
    memcpy(w, orig, sizeof w);
    assert(xxtea_encrypt_d62(w, 6U, kb));
    assert(memcmp(w, again, sizeof w) != 0);
    assert(xxtea_block_d62_verify_guard(true) == XXTEA_BLOCK_D62_OK);
    return 0;
}
