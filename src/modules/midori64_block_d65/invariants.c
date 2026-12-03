#include "interface.h"

midori64_block_d65_err_t midori64_block_d65_verify_guard(bool cond) {
    if (!cond) {
        return MIDORI64_BLOCK_D65_ERR_INVARIANT;
    }
    return MIDORI64_BLOCK_D65_OK;
}
