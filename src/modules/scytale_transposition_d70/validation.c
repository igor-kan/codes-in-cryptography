#include "interface.h"

scytale_transposition_d70_err_t scytale_transposition_d70_validate_len(size_t n) {
    if (n == 0) {
        return SCYTALE_TRANSPOSITION_D70_ERR_INVALID;
    }
    return SCYTALE_TRANSPOSITION_D70_OK;
}
