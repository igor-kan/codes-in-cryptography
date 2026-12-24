#include "interface.h"

tea_classic_d1224_err_t tea_classic_d1224_verify_guard(bool cond) {
    if (!cond) {
        return TEA_CLASSIC_D1224_ERR_INVARIANT;
    }
    return TEA_CLASSIC_D1224_OK;
}
