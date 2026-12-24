#include "interface.h"

tea_classic_d1224_err_t tea_classic_d1224_validate_len(size_t n) {
    if (n == 0) {
        return TEA_CLASSIC_D1224_ERR_INVALID;
    }
    return TEA_CLASSIC_D1224_OK;
}
