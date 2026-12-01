#include "interface.h"

balloon_kdf_d64_err_t balloon_kdf_d64_verify_guard(bool cond) {
    if (!cond) {
        return BALLOON_KDF_D64_ERR_INVARIANT;
    }
    return BALLOON_KDF_D64_OK;
}
