#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(groestl256_hash_d64_validate_len(1) == GROESTL256_HASH_D64_OK);
    groestl256_ctx_d64_t ctx;
    uint8_t d1[32];
    uint8_t d2[32];
    const char* msg = "abc";
    groestl256_hash_d64((const uint8_t*)msg, 3U, d1);
    groestl256_init_d64(&ctx);
    groestl256_update_d64(&ctx, (const uint8_t*)msg, 1U);
    groestl256_update_d64(&ctx, (const uint8_t*)msg + 1, 2U);
    groestl256_final_d64(&ctx, d2);
    assert(memcmp(d1, d2, 32U) == 0);
    uint8_t d3[32];
    groestl256_hash_d64((const uint8_t*)msg, 3U, d3);
    assert(memcmp(d1, d3, 32U) == 0);
    uint8_t acc = 0U;
    for (size_t i = 0U; i < 32U; ++i) acc |= d1[i];
    assert(acc != 0U);
    assert(groestl256_hash_d64_verify_guard(true) == GROESTL256_HASH_D64_OK);
    return 0;
}
