#include "interface.h"

speck64_128_d1223_err_t speck64_128_d1223_verify_guard(bool cond) {
    if (!cond) {
        return SPECK64_128_D1223_ERR_INVARIANT;
    }
    return SPECK64_128_D1223_OK;
}
