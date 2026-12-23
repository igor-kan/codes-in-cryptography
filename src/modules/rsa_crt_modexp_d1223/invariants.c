#include "interface.h"

rsa_crt_modexp_d1223_err_t rsa_crt_modexp_d1223_verify_guard(bool cond) {
    if (!cond) {
        return RSA_CRT_MODEXP_D1223_ERR_INVARIANT;
    }
    return RSA_CRT_MODEXP_D1223_OK;
}
