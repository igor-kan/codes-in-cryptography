#include "interface.h"

amsco_transposition_d72_err_t amsco_transposition_d72_validate_len(size_t n) {
    if (n == 0) {
        return AMSCO_TRANSPOSITION_D72_ERR_INVALID;
    }
    return AMSCO_TRANSPOSITION_D72_OK;
}
