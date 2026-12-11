#include "interface.h"

affine_cipher_d69_err_t affine_cipher_d69_validate_len(size_t n) {
    if (n == 0) {
        return AFFINE_CIPHER_D69_ERR_INVALID;
    }
    return AFFINE_CIPHER_D69_OK;
}
