#include "interface.h"

sha256_compress_d1223_err_t sha256_compress_d1223_validate_len(size_t n) {
    if (n == 0) {
        return SHA256_COMPRESS_D1223_ERR_INVALID;
    }
    return SHA256_COMPRESS_D1223_OK;
}
