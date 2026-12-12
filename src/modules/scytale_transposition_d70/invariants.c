#include "interface.h"

scytale_transposition_d70_err_t scytale_transposition_d70_verify_guard(bool cond) {
    if (!cond) {
        return SCYTALE_TRANSPOSITION_D70_ERR_INVARIANT;
    }
    return SCYTALE_TRANSPOSITION_D70_OK;
}
