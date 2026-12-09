#include "interface.h"

elgamal_d68_err_t elgamal_d68_verify_guard(bool cond) {
    if (!cond) {
        return ELGAMAL_D68_ERR_INVARIANT;
    }
    return ELGAMAL_D68_OK;
}
