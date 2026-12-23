#include "interface.h"

hkdf_expand_d1223_err_t hkdf_expand_d1223_verify_guard(bool cond) {
    if (!cond) {
        return HKDF_EXPAND_D1223_ERR_INVARIANT;
    }
    return HKDF_EXPAND_D1223_OK;
}
