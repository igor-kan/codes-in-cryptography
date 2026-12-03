#include "interface.h"

rectangle_block_d65_err_t rectangle_block_d65_verify_guard(bool cond) {
    if (!cond) {
        return RECTANGLE_BLOCK_D65_ERR_INVARIANT;
    }
    return RECTANGLE_BLOCK_D65_OK;
}
