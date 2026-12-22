#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(route_spiral_cipher_d72_validate_len(1) == ROUTE_SPIRAL_CIPHER_D72_OK);
    route_spiral_cipher_d72_t cipher;
    assert(route_spiral_cipher_d72_init(&cipher, 3U) == ROUTE_SPIRAL_CIPHER_D72_OK);
    char ct[16];
    char rt[16];
    assert(route_spiral_cipher_d72_encrypt(&cipher, "ABCDEFGHI", 9U, ct) == ROUTE_SPIRAL_CIPHER_D72_OK);
    assert(memcmp(ct, "ABCFIHGDE", 9U) == 0);
    assert(route_spiral_cipher_d72_decrypt(&cipher, ct, 9U, rt) == ROUTE_SPIRAL_CIPHER_D72_OK);
    assert(memcmp(rt, "ABCDEFGHI", 9U) == 0);
    assert(route_spiral_cipher_d72_encrypt(&cipher, "ABCDEFG", 7U, ct) == ROUTE_SPIRAL_CIPHER_D72_OK);
    assert(memcmp(ct, "ABCFGDE", 7U) == 0);
    assert(route_spiral_cipher_d72_decrypt(&cipher, ct, 7U, rt) == ROUTE_SPIRAL_CIPHER_D72_OK);
    assert(memcmp(rt, "ABCDEFG", 7U) == 0);
    assert(route_spiral_cipher_d72_init(&cipher, 0U) == ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS);
    assert(route_spiral_cipher_d72_init(&cipher, 17U) == ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS);
    assert(route_spiral_cipher_d72_init(&cipher, 4U) == ROUTE_SPIRAL_CIPHER_D72_OK);
    assert(route_spiral_cipher_d72_encrypt(&cipher, "AB!", 3U, rt) == ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID);
    assert(route_spiral_cipher_d72_verify_guard(true) == ROUTE_SPIRAL_CIPHER_D72_OK);
    return 0;
}
