#include "interface.h"

porta_cipher_d69_err_t porta_cipher_d69_verify_guard(bool cond) {
    if (!cond) {
        return PORTA_CIPHER_D69_ERR_INVARIANT;
    }
    return PORTA_CIPHER_D69_OK;
}
