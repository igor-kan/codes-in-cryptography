#include "interface.h"

adfgvx_cipher_d67_err_t adfgvx_cipher_d67_verify_guard(bool cond) {
    if (!cond) {
        return ADFGVX_CIPHER_D67_ERR_INVARIANT;
    }
    return ADFGVX_CIPHER_D67_OK;
}
