#include "interface.h"

trifid_cipher_d66_err_t trifid_cipher_d66_validate_len(size_t n) {
    if (n == 0) {
        return TRIFID_CIPHER_D66_ERR_INVALID;
    }
    return TRIFID_CIPHER_D66_OK;
}
