#include "interface.h"

sha512_sched_d1224_err_t sha512_sched_d1224_verify_guard(bool cond) {
    if (!cond) {
        return SHA512_SCHED_D1224_ERR_INVARIANT;
    }
    return SHA512_SCHED_D1224_OK;
}
