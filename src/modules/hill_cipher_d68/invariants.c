#include "interface.h"

hill_cipher_d68_err_t hill_cipher_d68_verify_guard(bool cond) {
    if (!cond) {
        return HILL_CIPHER_D68_ERR_INVARIANT;
    }
    return HILL_CIPHER_D68_OK;
}
