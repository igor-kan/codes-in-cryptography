#include "interface.h"

sm4_block_d65_err_t sm4_block_d65_validate_len(size_t n) {
    if (n == 0) {
        return SM4_BLOCK_D65_ERR_INVALID;
    }
    return SM4_BLOCK_D65_OK;
}
