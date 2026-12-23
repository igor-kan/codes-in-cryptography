#include "interface.h"

phillips_cipher_d73_err_t phillips_cipher_d73_validate_len(size_t n) {
    if (n == 0) {
        return PHILLIPS_CIPHER_D73_ERR_INVALID;
    }
    return PHILLIPS_CIPHER_D73_OK;
}
