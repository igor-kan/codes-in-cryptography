#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(jefferson_disk_d73_validate_len(1) == JEFFERSON_DISK_D73_OK);
    jefferson_disk_d73_t cipher;
    assert(jefferson_disk_d73_init(&cipher, "", 0U, 2U, 1U) == JEFFERSON_DISK_D73_OK);
    char ct[16];
    char rt[16];
    assert(jefferson_disk_d73_encrypt(&cipher, "HELLO", 5U, ct) == JEFFERSON_DISK_D73_OK);
    assert(memcmp(ct, "IGNOR", 5U) == 0);
    assert(jefferson_disk_d73_decrypt(&cipher, ct, 5U, rt) == JEFFERSON_DISK_D73_OK);
    assert(memcmp(rt, "HELLO", 5U) == 0);
    assert(jefferson_disk_d73_init(&cipher, "KEY", 3U, 0U, 1U) == JEFFERSON_DISK_D73_ERR_BOUNDS);
    assert(jefferson_disk_d73_init(&cipher, "KEY", 3U, 9U, 1U) == JEFFERSON_DISK_D73_ERR_BOUNDS);
    assert(jefferson_disk_d73_init(&cipher, "KEY", 3U, 2U, 0U) == JEFFERSON_DISK_D73_ERR_BOUNDS);
    assert(jefferson_disk_d73_init(&cipher, "KEY", 3U, 2U, 26U) == JEFFERSON_DISK_D73_ERR_BOUNDS);
    assert(jefferson_disk_d73_init(&cipher, "K1", 2U, 2U, 1U) == JEFFERSON_DISK_D73_ERR_INVALID);
    assert(jefferson_disk_d73_encrypt(&cipher, "A", 1U, rt) == JEFFERSON_DISK_D73_ERR_INVALID);
    assert(jefferson_disk_d73_init(&cipher, "KEY", 3U, 4U, 3U) == JEFFERSON_DISK_D73_OK);
    assert(jefferson_disk_d73_encrypt(&cipher, "AB!", 3U, rt) == JEFFERSON_DISK_D73_ERR_INVALID);
    assert(jefferson_disk_d73_verify_guard(true) == JEFFERSON_DISK_D73_OK);
    return 0;
}
