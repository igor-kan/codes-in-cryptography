#include "interface.h"

trifid_cipher_d66_err_t trifid_cipher_d66_verify_guard(bool cond) {
    if (!cond) {
        return TRIFID_CIPHER_D66_ERR_INVARIANT;
    }
    return TRIFID_CIPHER_D66_OK;
}
