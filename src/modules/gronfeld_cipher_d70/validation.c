#include "interface.h"

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_validate_len(size_t n) {
    if (n == 0) {
        return GRONFELD_CIPHER_D70_ERR_INVALID;
    }
    return GRONFELD_CIPHER_D70_OK;
}
