#include "interface.h"

alberti_cipher_d73_err_t alberti_cipher_d73_verify_guard(bool cond) {
    if (!cond) {
        return ALBERTI_CIPHER_D73_ERR_INVARIANT;
    }
    return ALBERTI_CIPHER_D73_OK;
}
