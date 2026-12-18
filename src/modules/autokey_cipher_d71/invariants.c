#include "interface.h"

autokey_cipher_d71_err_t autokey_cipher_d71_verify_guard(bool cond) {
    if (!cond) {
        return AUTOKEY_CIPHER_D71_ERR_INVARIANT;
    }
    return AUTOKEY_CIPHER_D71_OK;
}
