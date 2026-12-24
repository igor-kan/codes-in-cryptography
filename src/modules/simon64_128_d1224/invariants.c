#include "interface.h"

simon64_128_d1224_err_t simon64_128_d1224_verify_guard(bool cond) {
    if (!cond) {
        return SIMON64_128_D1224_ERR_INVARIANT;
    }
    return SIMON64_128_D1224_OK;
}
