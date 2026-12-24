#include "interface.h"

ec_fp_add_d1224_err_t ec_fp_add_d1224_verify_guard(bool cond) {
    if (!cond) {
        return EC_FP_ADD_D1224_ERR_INVARIANT;
    }
    return EC_FP_ADD_D1224_OK;
}
