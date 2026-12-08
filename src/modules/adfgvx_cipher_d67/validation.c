#include "interface.h"

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_validate_len(size_t n) {
    if (n == 0) {
        return ADFGVX_CIPHER_D67_ERR_INVALID;
    }
    return ADFGVX_CIPHER_D67_OK;
}
