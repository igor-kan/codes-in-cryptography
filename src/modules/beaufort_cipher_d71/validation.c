#include "interface.h"

beaufort_cipher_d71_err_t beaufort_cipher_d71_validate_len(size_t n) {
    if (n == 0) {
        return BEAUFORT_CIPHER_D71_ERR_INVALID;
    }
    return BEAUFORT_CIPHER_D71_OK;
}
