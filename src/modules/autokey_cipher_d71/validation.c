#include "interface.h"

autokey_cipher_d71_err_t autokey_cipher_d71_validate_len(size_t n) {
    if (n == 0) {
        return AUTOKEY_CIPHER_D71_ERR_INVALID;
    }
    return AUTOKEY_CIPHER_D71_OK;
}
