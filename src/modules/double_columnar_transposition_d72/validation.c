#include "interface.h"

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_validate_len(size_t n) {
    if (n == 0) {
        return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVALID;
    }
    return DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK;
}
