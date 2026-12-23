#include "interface.h"

ascon_perm_d1223_err_t ascon_perm_d1223_validate_len(size_t n) {
    if (n == 0) {
        return ASCON_PERM_D1223_ERR_INVALID;
    }
    return ASCON_PERM_D1223_OK;
}
