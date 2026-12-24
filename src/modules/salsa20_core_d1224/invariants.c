#include "interface.h"

salsa20_core_d1224_err_t salsa20_core_d1224_verify_guard(bool cond) {
    if (!cond) {
        return SALSA20_CORE_D1224_ERR_INVARIANT;
    }
    return SALSA20_CORE_D1224_OK;
}
