#include "interface.h"

ascon_perm_d1223_err_t ascon_perm_d1223_verify_guard(bool cond) {
    if (!cond) {
        return ASCON_PERM_D1223_ERR_INVARIANT;
    }
    return ASCON_PERM_D1223_OK;
}
