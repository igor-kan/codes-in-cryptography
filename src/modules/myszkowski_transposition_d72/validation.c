#include "interface.h"

myszkowski_transposition_d72_err_t myszkowski_transposition_d72_validate_len(size_t n) {
    if (n == 0) {
        return MYSZKOWSKI_TRANSPOSITION_D72_ERR_INVALID;
    }
    return MYSZKOWSKI_TRANSPOSITION_D72_OK;
}
