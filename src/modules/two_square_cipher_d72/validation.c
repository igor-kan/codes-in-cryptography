#include "interface.h"

two_square_cipher_d72_err_t two_square_cipher_d72_validate_len(size_t n) {
    if (n == 0) {
        return TWO_SQUARE_CIPHER_D72_ERR_INVALID;
    }
    return TWO_SQUARE_CIPHER_D72_OK;
}
