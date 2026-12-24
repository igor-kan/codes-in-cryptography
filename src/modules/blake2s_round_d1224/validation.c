#include "interface.h"

blake2s_round_d1224_err_t blake2s_round_d1224_validate_len(size_t n) {
    if (n == 0) {
        return BLAKE2S_ROUND_D1224_ERR_INVALID;
    }
    return BLAKE2S_ROUND_D1224_OK;
}
