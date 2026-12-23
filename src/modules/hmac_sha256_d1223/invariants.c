#include "interface.h"

hmac_sha256_d1223_err_t hmac_sha256_d1223_verify_guard(bool cond) {
    if (!cond) {
        return HMAC_SHA256_D1223_ERR_INVARIANT;
    }
    return HMAC_SHA256_D1223_OK;
}
