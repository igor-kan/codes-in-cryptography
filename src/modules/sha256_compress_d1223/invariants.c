#include "interface.h"

sha256_compress_d1223_err_t sha256_compress_d1223_verify_guard(bool cond) {
    if (!cond) {
        return SHA256_COMPRESS_D1223_ERR_INVARIANT;
    }
    return SHA256_COMPRESS_D1223_OK;
}
