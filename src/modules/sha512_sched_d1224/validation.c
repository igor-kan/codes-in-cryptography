#include "interface.h"

sha512_sched_d1224_err_t sha512_sched_d1224_validate_len(size_t n) {
    if (n == 0) {
        return SHA512_SCHED_D1224_ERR_INVALID;
    }
    return SHA512_SCHED_D1224_OK;
}
