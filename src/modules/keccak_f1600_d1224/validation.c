#include "interface.h"

keccak_f1600_d1224_err_t keccak_f1600_d1224_validate_len(size_t n) {
    if (n == 0) {
        return KECCAK_F1600_D1224_ERR_INVALID;
    }
    return KECCAK_F1600_D1224_OK;
}
