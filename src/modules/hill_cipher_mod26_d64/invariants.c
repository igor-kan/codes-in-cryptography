#include "interface.h"

hill_cipher_mod26_d64_err_t hill_cipher_mod26_d64_verify_guard(bool cond) {
    if (!cond) {
        return HILL_CIPHER_MOD26_D64_ERR_INVARIANT;
    }
    return HILL_CIPHER_MOD26_D64_OK;
}
