#include "interface.h"

beaufort_cipher_d71_err_t beaufort_cipher_d71_verify_guard(bool cond) {
    if (!cond) {
        return BEAUFORT_CIPHER_D71_ERR_INVARIANT;
    }
    return BEAUFORT_CIPHER_D71_OK;
}
