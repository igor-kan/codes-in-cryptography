#include "interface.h"

lwe_regev_d67_err_t lwe_regev_d67_validate_len(size_t n) {
    if (n == 0) {
        return LWE_REGEV_D67_ERR_INVALID;
    }
    return LWE_REGEV_D67_OK;
}
