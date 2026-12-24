#include "interface.h"

simon64_128_d1224_err_t simon64_128_d1224_validate_len(size_t n) {
    if (n == 0) {
        return SIMON64_128_D1224_ERR_INVALID;
    }
    return SIMON64_128_D1224_OK;
}
