#include "interface.h"

salsa20_core_d1224_err_t salsa20_core_d1224_validate_len(size_t n) {
    if (n == 0) {
        return SALSA20_CORE_D1224_ERR_INVALID;
    }
    return SALSA20_CORE_D1224_OK;
}
