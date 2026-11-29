#include "interface.h"

bbs_modular_prng_d62_err_t bbs_modular_prng_d62_verify_guard(bool cond) {
    if (!cond) {
        return BBS_MODULAR_PRNG_D62_ERR_INVARIANT;
    }
    return BBS_MODULAR_PRNG_D62_OK;
}
