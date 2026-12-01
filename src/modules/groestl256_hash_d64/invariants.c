#include "interface.h"

groestl256_hash_d64_err_t groestl256_hash_d64_verify_guard(bool cond) {
    if (!cond) {
        return GROESTL256_HASH_D64_ERR_INVARIANT;
    }
    return GROESTL256_HASH_D64_OK;
}
