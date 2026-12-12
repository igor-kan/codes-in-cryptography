#include "interface.h"

baconian_cipher_d70_err_t baconian_cipher_d70_validate_len(size_t n) {
    if (n == 0) {
        return BACONIAN_CIPHER_D70_ERR_INVALID;
    }
    return BACONIAN_CIPHER_D70_OK;
}
