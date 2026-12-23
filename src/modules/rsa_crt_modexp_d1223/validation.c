#include "interface.h"

rsa_crt_modexp_d1223_err_t rsa_crt_modexp_d1223_validate_len(size_t n) {
    if (n == 0) {
        return RSA_CRT_MODEXP_D1223_ERR_INVALID;
    }
    return RSA_CRT_MODEXP_D1223_OK;
}
