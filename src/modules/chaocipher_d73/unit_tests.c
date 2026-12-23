#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(chaocipher_d73_validate_len(1) == CHAOCIPHER_D73_OK);
    chaocipher_d73_t cipher;
    assert(chaocipher_d73_init(&cipher, "KEY", 3U, "WORD", 4U) == CHAOCIPHER_D73_OK);
    char ct[16];
    char rt[16];
    assert(chaocipher_d73_encrypt(&cipher, "HELLO", 5U, ct) == CHAOCIPHER_D73_OK);
    assert(memcmp(ct, "IDLIM", 5U) == 0);
    assert(chaocipher_d73_decrypt(&cipher, ct, 5U, rt) == CHAOCIPHER_D73_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(chaocipher_d73_init(&cipher, "", 0U, "", 0U) == CHAOCIPHER_D73_OK);
    assert(chaocipher_d73_encrypt(&cipher, "HELLO", 5U, ct) == CHAOCIPHER_D73_OK);
    assert(memcmp(ct, "HDJHI", 5U) == 0);
    assert(chaocipher_d73_decrypt(&cipher, ct, 5U, rt) == CHAOCIPHER_D73_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(chaocipher_d73_init(&cipher, "K1", 2U, "WORD", 4U) == CHAOCIPHER_D73_ERR_INVALID);
    assert(chaocipher_d73_encrypt(&cipher, "A", 1U, rt) == CHAOCIPHER_D73_ERR_INVALID);
    assert(chaocipher_d73_init(&cipher, "A", 65U, "B", 1U) == CHAOCIPHER_D73_ERR_BOUNDS);
    assert(chaocipher_d73_init(&cipher, "KEY", 3U, "WORD", 4U) == CHAOCIPHER_D73_OK);
    assert(chaocipher_d73_encrypt(&cipher, "AB!", 3U, rt) == CHAOCIPHER_D73_ERR_INVALID);
    assert(chaocipher_d73_verify_guard(true) == CHAOCIPHER_D73_OK);
    return 0;
}
