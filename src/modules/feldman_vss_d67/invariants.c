#include "interface.h"

feldman_vss_d67_err_t feldman_vss_d67_verify_guard(bool cond) {
    if (!cond) {
        return FELDMAN_VSS_D67_ERR_INVARIANT;
    }
    return FELDMAN_VSS_D67_OK;
}
