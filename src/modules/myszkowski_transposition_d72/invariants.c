#include "interface.h"

myszkowski_transposition_d72_err_t myszkowski_transposition_d72_verify_guard(bool cond) {
    if (!cond) {
        return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVARIANT;
    }
    return MYSZKOWSKI_TRANSPOSITION_D72_OK;
}
