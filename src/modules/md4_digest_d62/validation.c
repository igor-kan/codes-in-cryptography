#include "interface.h"

md4_digest_d62_err_t md4_digest_d62_validate_len(size_t n) {
    if (n == 0) {
        return MD4_DIGEST_D62_ERR_INVALID;
    }
    return MD4_DIGEST_D62_OK;
}
