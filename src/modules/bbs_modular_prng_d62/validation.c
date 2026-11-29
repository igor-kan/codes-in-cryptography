#include "interface.h"

bbs_modular_prng_d62_err_t bbs_modular_prng_d62_validate_len(size_t n) {
    if (n == 0) {
        return BBS_MODULAR_PRNG_D62_ERR_INVALID;
    }
    return BBS_MODULAR_PRNG_D62_OK;
}
