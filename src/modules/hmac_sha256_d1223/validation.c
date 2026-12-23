#include "interface.h"

hmac_sha256_d1223_err_t hmac_sha256_d1223_validate_len(size_t n) {
    if (n == 0) {
        return HMAC_SHA256_D1223_ERR_INVALID;
    }
    return HMAC_SHA256_D1223_OK;
}
