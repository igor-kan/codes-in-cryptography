#include "interface.h"

shamir_gf257_d1223_err_t shamir_gf257_d1223_validate_len(size_t n) {
    if (n == 0) {
        return SHAMIR_GF257_D1223_ERR_INVALID;
    }
    return SHAMIR_GF257_D1223_OK;
}
