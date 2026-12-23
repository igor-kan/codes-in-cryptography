#include "interface.h"

bazeries_cipher_d73_err_t bazeries_cipher_d73_verify_guard(bool cond) {
    if (!cond) {
        return BAZERIES_CIPHER_D73_ERR_INVARIANT;
    }
    return BAZERIES_CIPHER_D73_OK;
}
