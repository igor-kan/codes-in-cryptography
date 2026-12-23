#include "interface.h"

xtea_feistel_d1223_err_t xtea_feistel_d1223_verify_guard(bool cond) {
    if (!cond) {
        return XTEA_FEISTEL_D1223_ERR_INVARIANT;
    }
    return XTEA_FEISTEL_D1223_OK;
}
