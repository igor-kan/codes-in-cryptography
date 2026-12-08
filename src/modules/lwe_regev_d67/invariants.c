#include "interface.h"

lwe_regev_d67_err_t lwe_regev_d67_verify_guard(bool cond) {
    if (!cond) {
        return LWE_REGEV_D67_ERR_INVARIANT;
    }
    return LWE_REGEV_D67_OK;
}
