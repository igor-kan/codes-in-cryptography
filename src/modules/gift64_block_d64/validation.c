#include "interface.h"

gift64_block_d64_err_t gift64_block_d64_validate_len(size_t n) {
    if (n == 0) {
        return GIFT64_BLOCK_D64_ERR_INVALID;
    }
    return GIFT64_BLOCK_D64_OK;
}
