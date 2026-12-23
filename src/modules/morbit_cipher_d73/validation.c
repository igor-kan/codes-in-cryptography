#include "interface.h"

morbit_cipher_d73_err_t morbit_cipher_d73_validate_len(size_t n) {
    if (n == 0) {
        return MORBIT_CIPHER_D73_ERR_INVALID;
    }
    return MORBIT_CIPHER_D73_OK;
}
