#include "interface.h"

feldman_vss_d67_err_t feldman_vss_d67_validate_len(size_t n) {
    if (n == 0) {
        return FELDMAN_VSS_D67_ERR_INVALID;
    }
    return FELDMAN_VSS_D67_OK;
}
