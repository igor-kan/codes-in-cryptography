#include "interface.h"

keccak_f1600_d1224_err_t keccak_f1600_d1224_verify_guard(bool cond) {
    if (!cond) {
        return KECCAK_F1600_D1224_ERR_INVARIANT;
    }
    return KECCAK_F1600_D1224_OK;
}
