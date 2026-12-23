#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(hmac_sha256_d1223_validate_len(1) == HMAC_SHA256_D1223_OK);
    const uint8_t key[4] = {'J','e','f','e'};
    const char* msg_s = "what do ya want for nothing?";
    uint8_t tag[32];
    hmac_sha256_d1223(key, 4, (const uint8_t*)msg_s, 28, tag);
    assert(tag[0] == 0x5b && tag[1] == 0xdc && tag[30] == 0x38 && tag[31] == 0x43);
    assert(hmac_sha256_d1223_verify_guard(true) == HMAC_SHA256_D1223_OK);
    return 0;
}
