#include "interface.h"

idea_block_d66_err_t idea_block_d66_verify_guard(bool cond) {
    if (!cond) {
        return IDEA_BLOCK_D66_ERR_INVARIANT;
    }
    return IDEA_BLOCK_D66_OK;
}
