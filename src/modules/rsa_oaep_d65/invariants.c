#include "interface.h"

rsa_oaep_d65_err_t rsa_oaep_d65_verify_guard(bool cond) {
    if (!cond) {
        return RSA_OAEP_D65_ERR_INVARIANT;
    }
    return RSA_OAEP_D65_OK;
}
