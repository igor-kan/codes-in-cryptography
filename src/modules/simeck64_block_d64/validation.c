#include "interface.h"

simeck64_block_d64_err_t simeck64_block_d64_validate_len(size_t n) {
    if (n == 0) {
        return SIMECK64_BLOCK_D64_ERR_INVALID;
    }
    return SIMECK64_BLOCK_D64_OK;
}
