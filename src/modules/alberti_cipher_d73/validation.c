#include "interface.h"

alberti_cipher_d73_err_t alberti_cipher_d73_validate_len(size_t n) {
    if (n == 0) {
        return ALBERTI_CIPHER_D73_ERR_INVALID;
    }
    return ALBERTI_CIPHER_D73_OK;
}
