#include "interface.h"

blind_signature_d67_err_t blind_signature_d67_validate_len(size_t n) {
    if (n == 0) {
        return BLIND_SIGNATURE_D67_ERR_INVALID;
    }
    return BLIND_SIGNATURE_D67_OK;
}
