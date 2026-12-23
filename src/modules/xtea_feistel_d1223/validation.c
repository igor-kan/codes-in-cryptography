#include "interface.h"

xtea_feistel_d1223_err_t xtea_feistel_d1223_validate_len(size_t n) {
    if (n == 0) {
        return XTEA_FEISTEL_D1223_ERR_INVALID;
    }
    return XTEA_FEISTEL_D1223_OK;
}
