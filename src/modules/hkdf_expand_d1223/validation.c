#include "interface.h"

hkdf_expand_d1223_err_t hkdf_expand_d1223_validate_len(size_t n) {
    if (n == 0) {
        return HKDF_EXPAND_D1223_ERR_INVALID;
    }
    return HKDF_EXPAND_D1223_OK;
}
