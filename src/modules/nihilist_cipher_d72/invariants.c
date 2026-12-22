#include "interface.h"

nihilist_cipher_d72_err_t nihilist_cipher_d72_verify_guard(bool cond) {
    if (!cond) {
        return NIHILIST_CIPHER_D72_ERR_INVARIANT;
    }
    return NIHILIST_CIPHER_D72_OK;
}
