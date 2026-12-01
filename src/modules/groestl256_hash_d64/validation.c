#include "interface.h"

groestl256_hash_d64_err_t groestl256_hash_d64_validate_len(size_t n) {
    if (n == 0) {
        return GROESTL256_HASH_D64_ERR_INVALID;
    }
    return GROESTL256_HASH_D64_OK;
}
