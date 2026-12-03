#include "interface.h"

sm4_block_d65_err_t sm4_block_d65_verify_guard(bool cond) {
    if (!cond) {
        return SM4_BLOCK_D65_ERR_INVARIANT;
    }
    return SM4_BLOCK_D65_OK;
}
