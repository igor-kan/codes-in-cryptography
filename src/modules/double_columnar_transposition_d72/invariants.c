#include "interface.h"

double_columnar_transposition_d72_err_t double_columnar_transposition_d72_verify_guard(bool cond) {
    if (!cond) {
        return DOUBLE_COLUMNAR_TRANSPOSITION_D72_ERR_INVARIANT;
    }
    return DOUBLE_COLUMNAR_TRANSPOSITION_D72_OK;
}
