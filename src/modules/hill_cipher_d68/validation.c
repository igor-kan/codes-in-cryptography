#include "interface.h"

hill_cipher_d68_err_t hill_cipher_d68_validate_len(size_t n) {
    if (n == 0) {
        return HILL_CIPHER_D68_ERR_INVALID;
    }
    return HILL_CIPHER_D68_OK;
}
