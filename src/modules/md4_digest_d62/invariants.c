#include "interface.h"

md4_digest_d62_err_t md4_digest_d62_verify_guard(bool cond) {
    if (!cond) {
        return MD4_DIGEST_D62_ERR_INVARIANT;
    }
    return MD4_DIGEST_D62_OK;
}
