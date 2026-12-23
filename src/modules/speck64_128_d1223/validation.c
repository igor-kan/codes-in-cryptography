#include "interface.h"

speck64_128_d1223_err_t speck64_128_d1223_validate_len(size_t n) {
    if (n == 0) {
        return SPECK64_128_D1223_ERR_INVALID;
    }
    return SPECK64_128_D1223_OK;
}
