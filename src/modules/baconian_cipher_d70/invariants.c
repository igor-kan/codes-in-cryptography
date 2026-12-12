#include "interface.h"

baconian_cipher_d70_err_t baconian_cipher_d70_verify_guard(bool cond) {
    if (!cond) {
        return BACONIAN_CIPHER_D70_ERR_INVARIANT;
    }
    return BACONIAN_CIPHER_D70_OK;
}
