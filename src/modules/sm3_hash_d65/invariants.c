#include "interface.h"

sm3_hash_d65_err_t sm3_hash_d65_verify_guard(bool cond) {
    if (!cond) {
        return SM3_HASH_D65_ERR_INVARIANT;
    }
    return SM3_HASH_D65_OK;
}
