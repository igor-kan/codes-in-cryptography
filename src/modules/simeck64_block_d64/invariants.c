#include "interface.h"

simeck64_block_d64_err_t simeck64_block_d64_verify_guard(bool cond) {
    if (!cond) {
        return SIMECK64_BLOCK_D64_ERR_INVARIANT;
    }
    return SIMECK64_BLOCK_D64_OK;
}
