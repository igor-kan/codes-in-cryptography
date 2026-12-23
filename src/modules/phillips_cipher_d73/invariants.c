#include "interface.h"

phillips_cipher_d73_err_t phillips_cipher_d73_verify_guard(bool cond) {
    if (!cond) {
        return PHILLIPS_CIPHER_D73_ERR_INVARIANT;
    }
    return PHILLIPS_CIPHER_D73_OK;
}
