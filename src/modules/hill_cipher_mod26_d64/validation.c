#include "interface.h"

hill_cipher_mod26_d64_err_t hill_cipher_mod26_d64_validate_len(size_t n) {
    if (n == 0) {
        return HILL_CIPHER_MOD26_D64_ERR_INVALID;
    }
    return HILL_CIPHER_MOD26_D64_OK;
}
