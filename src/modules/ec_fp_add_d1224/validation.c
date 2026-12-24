#include "interface.h"

ec_fp_add_d1224_err_t ec_fp_add_d1224_validate_len(size_t n) {
    if (n == 0) {
        return EC_FP_ADD_D1224_ERR_INVALID;
    }
    return EC_FP_ADD_D1224_OK;
}
