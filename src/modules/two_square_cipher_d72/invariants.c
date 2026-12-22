#include "interface.h"

two_square_cipher_d72_err_t two_square_cipher_d72_verify_guard(bool cond) {
    if (!cond) {
        return TWO_SQUARE_CIPHER_D72_ERR_INVARIANT;
    }
    return TWO_SQUARE_CIPHER_D72_OK;
}
