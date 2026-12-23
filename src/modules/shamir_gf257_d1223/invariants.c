#include "interface.h"

shamir_gf257_d1223_err_t shamir_gf257_d1223_verify_guard(bool cond) {
    if (!cond) {
        return SHAMIR_GF257_D1223_ERR_INVARIANT;
    }
    return SHAMIR_GF257_D1223_OK;
}
