#include "interface.h"

rsa_oaep_d65_err_t rsa_oaep_d65_validate_len(size_t n) {
    if (n == 0) {
        return RSA_OAEP_D65_ERR_INVALID;
    }
    return RSA_OAEP_D65_OK;
}
