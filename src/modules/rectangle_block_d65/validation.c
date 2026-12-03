#include "interface.h"

rectangle_block_d65_err_t rectangle_block_d65_validate_len(size_t n) {
    if (n == 0) {
        return RECTANGLE_BLOCK_D65_ERR_INVALID;
    }
    return RECTANGLE_BLOCK_D65_OK;
}
