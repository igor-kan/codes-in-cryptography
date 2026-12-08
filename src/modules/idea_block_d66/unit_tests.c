#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(idea_block_d66_validate_len(1) == IDEA_BLOCK_D66_OK);
    idea_block_d66_key_t key;
    uint8_t mk[16] = {0x00U,0x01U,0x00U,0x02U,0x00U,0x03U,0x00U,0x04U,0x00U,0x05U,0x00U,0x06U,0x00U,0x07U,0x00U,0x08U};
    uint8_t pt[8] = {0x00U,0x00U,0x00U,0x01U,0x00U,0x02U,0x00U,0x03U};
    uint8_t expect[8] = {0x11U,0xfbU,0xedU,0x2bU,0x01U,0x98U,0x6dU,0xe5U};
    uint8_t ct[8];
    uint8_t rt[8];
    idea_block_d66_set_key(&key, mk);
    idea_block_d66_encrypt_block(&key, pt, ct);
    assert(memcmp(ct, expect, 8U) == 0);
    idea_block_d66_decrypt_block(&key, ct, rt);
    assert(memcmp(pt, rt, 8U) == 0);
    uint8_t mk2[16];
    for (size_t i = 0U; i < 16U; ++i) mk2[i] = (uint8_t)(mk[i] ^ 0x5aU);
    idea_block_d66_key_t key2;
    uint8_t ct2[8];
    idea_block_d66_set_key(&key2, mk2);
    idea_block_d66_encrypt_block(&key2, pt, ct2);
    assert(memcmp(ct, ct2, 8U) != 0);
    assert(idea_block_d66_verify_guard(true) == IDEA_BLOCK_D66_OK);
    return 0;
}
