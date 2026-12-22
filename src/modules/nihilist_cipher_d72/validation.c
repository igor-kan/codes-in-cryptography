#include "interface.h"

nihilist_cipher_d72_err_t nihilist_cipher_d72_validate_len(size_t n) {
    if (n == 0) {
        return NIHILIST_CIPHER_D72_ERR_INVALID;
    }
    return NIHILIST_CIPHER_D72_OK;
}
