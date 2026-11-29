#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(md4_digest_d62_validate_len(1) == MD4_DIGEST_D62_OK);
    uint8_t empty[16];
    const uint8_t empty_expect[16] = {0x31U, 0xd6U, 0xcfU, 0xe0U, 0xd1U, 0x6aU, 0xe9U, 0x31U,
                                      0xb7U, 0x3cU, 0x59U, 0xd7U, 0xe0U, 0xc0U, 0x89U, 0xc0U};
    md4_digest_d62(NULL, 0U, empty);
    assert(memcmp(empty, empty_expect, 16U) == 0);
    uint8_t abc[16];
    const uint8_t abc_expect[16] = {0xa4U, 0x48U, 0x01U, 0x7aU, 0xafU, 0x21U, 0xd8U, 0x52U,
                                    0x5fU, 0xc1U, 0x0aU, 0xe8U, 0x7aU, 0xa6U, 0x72U, 0x9dU};
    md4_digest_d62((const uint8_t*)"abc", 3U, abc);
    assert(memcmp(abc, abc_expect, 16U) == 0);
    md4_ctx_d62_t ctx;
    md4_init_d62(&ctx);
    md4_update_d62(&ctx, (const uint8_t*)"a", 1U);
    md4_update_d62(&ctx, (const uint8_t*)"bc", 2U);
    uint8_t streamed[16];
    md4_final_d62(&ctx, streamed);
    assert(memcmp(streamed, abc, 16U) == 0);
    uint8_t changed[16];
    md4_digest_d62((const uint8_t*)"abd", 3U, changed);
    assert(memcmp(changed, abc, 16U) != 0);
    assert(md4_digest_d62_verify_guard(true) == MD4_DIGEST_D62_OK);
    return 0;
}
