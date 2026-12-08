#include "interface.h"

idea_block_d66_err_t idea_block_d66_validate_len(size_t n) {
    if (n == 0) {
        return IDEA_BLOCK_D66_ERR_INVALID;
    }
    return IDEA_BLOCK_D66_OK;
}
