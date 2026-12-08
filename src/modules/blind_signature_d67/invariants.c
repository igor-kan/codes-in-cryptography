#include "interface.h"

blind_signature_d67_err_t blind_signature_d67_verify_guard(bool cond) {
    if (!cond) {
        return BLIND_SIGNATURE_D67_ERR_INVARIANT;
    }
    return BLIND_SIGNATURE_D67_OK;
}
