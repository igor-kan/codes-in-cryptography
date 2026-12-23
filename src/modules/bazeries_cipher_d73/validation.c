#include "interface.h"

bazeries_cipher_d73_err_t bazeries_cipher_d73_validate_len(size_t n) {
    if (n == 0) {
        return BAZERIES_CIPHER_D73_ERR_INVALID;
    }
    return BAZERIES_CIPHER_D73_OK;
}
