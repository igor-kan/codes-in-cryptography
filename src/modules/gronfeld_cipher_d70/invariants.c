#include "interface.h"

gronfeld_cipher_d70_err_t gronfeld_cipher_d70_verify_guard(bool cond) {
    if (!cond) {
        return GRONFELD_CIPHER_D70_ERR_INVARIANT;
    }
    return GRONFELD_CIPHER_D70_OK;
}
