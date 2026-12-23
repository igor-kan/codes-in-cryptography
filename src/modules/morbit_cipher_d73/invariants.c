#include "interface.h"

morbit_cipher_d73_err_t morbit_cipher_d73_verify_guard(bool cond) {
    if (!cond) {
        return MORBIT_CIPHER_D73_ERR_INVARIANT;
    }
    return MORBIT_CIPHER_D73_OK;
}
