#include "interface.h"

midori64_block_d65_err_t midori64_block_d65_validate_len(size_t n) {
    if (n == 0) {
        return MIDORI64_BLOCK_D65_ERR_INVALID;
    }
    return MIDORI64_BLOCK_D65_OK;
}
