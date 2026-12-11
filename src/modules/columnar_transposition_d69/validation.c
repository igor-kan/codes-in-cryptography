#include "interface.h"

columnar_transposition_d69_err_t columnar_transposition_d69_validate_len(size_t n) {
    if (n == 0) {
        return COLUMNAR_TRANSPOSITION_D69_ERR_INVALID;
    }
    return COLUMNAR_TRANSPOSITION_D69_OK;
}
