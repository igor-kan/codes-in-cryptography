#include "interface.h"

trithemius_cipher_d71_err_t trithemius_cipher_d71_validate_len(size_t n) {
    if (n == 0) {
        return TRITHEMIUS_CIPHER_D71_ERR_INVALID;
    }
    return TRITHEMIUS_CIPHER_D71_OK;
}
