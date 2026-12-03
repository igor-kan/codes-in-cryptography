#include "interface.h"

sm3_hash_d65_err_t sm3_hash_d65_validate_len(size_t n) {
    if (n == 0) {
        return SM3_HASH_D65_ERR_INVALID;
    }
    return SM3_HASH_D65_OK;
}
