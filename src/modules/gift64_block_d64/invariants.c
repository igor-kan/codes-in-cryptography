#include "interface.h"

gift64_block_d64_err_t gift64_block_d64_verify_guard(bool cond) {
    if (!cond) {
        return GIFT64_BLOCK_D64_ERR_INVARIANT;
    }
    return GIFT64_BLOCK_D64_OK;
}
