#include "interface.h"

affine_cipher_d69_err_t affine_cipher_d69_verify_guard(bool cond) {
    if (!cond) {
        return AFFINE_CIPHER_D69_ERR_INVARIANT;
    }
    return AFFINE_CIPHER_D69_OK;
}
