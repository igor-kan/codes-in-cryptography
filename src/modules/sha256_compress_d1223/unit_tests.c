#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(sha256_compress_d1223_validate_len(1) == SHA256_COMPRESS_D1223_OK);
    const uint8_t msg[3] = {'a','b','c'};
    uint8_t dig[32];
    sha256_digest_d1223(msg, 3, dig);
    assert(dig[0] == 0xba && dig[1] == 0x78 && dig[30] == 0x15 && dig[31] == 0xad);
    assert(sha256_compress_d1223_verify_guard(true) == SHA256_COMPRESS_D1223_OK);
    return 0;
}
