#include "interface.h"

porta_cipher_d69_err_t porta_cipher_d69_validate_len(size_t n) {
    if (n == 0) {
        return PORTA_CIPHER_D69_ERR_INVALID;
    }
    return PORTA_CIPHER_D69_OK;
}
