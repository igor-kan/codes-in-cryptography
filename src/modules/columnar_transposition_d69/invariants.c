#include "interface.h"

columnar_transposition_d69_err_t columnar_transposition_d69_verify_guard(bool cond) {
    if (!cond) {
        return COLUMNAR_TRANSPOSITION_D69_ERR_INVARIANT;
    }
    return COLUMNAR_TRANSPOSITION_D69_OK;
}
