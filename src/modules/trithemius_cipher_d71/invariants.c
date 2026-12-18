#include "interface.h"

trithemius_cipher_d71_err_t trithemius_cipher_d71_verify_guard(bool cond) {
    if (!cond) {
        return TRITHEMIUS_CIPHER_D71_ERR_INVARIANT;
    }
    return TRITHEMIUS_CIPHER_D71_OK;
}
