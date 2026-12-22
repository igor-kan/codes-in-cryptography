#include "interface.h"

amsco_transposition_d72_err_t amsco_transposition_d72_verify_guard(bool cond) {
    if (!cond) {
        return AMSCO_TRANSPOSITION_D72_ERR_INVARIANT;
    }
    return AMSCO_TRANSPOSITION_D72_OK;
}
