#include "interface.h"

elgamal_d68_err_t elgamal_d68_validate_len(size_t n) {
    if (n == 0) {
        return ELGAMAL_D68_ERR_INVALID;
    }
    return ELGAMAL_D68_OK;
}
