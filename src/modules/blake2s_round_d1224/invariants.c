#include "interface.h"

blake2s_round_d1224_err_t blake2s_round_d1224_verify_guard(bool cond) {
    if (!cond) {
        return BLAKE2S_ROUND_D1224_ERR_INVARIANT;
    }
    return BLAKE2S_ROUND_D1224_OK;
}
