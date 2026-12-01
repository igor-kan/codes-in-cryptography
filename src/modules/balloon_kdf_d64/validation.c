#include "interface.h"

balloon_kdf_d64_err_t balloon_kdf_d64_validate_len(size_t n) {
    if (n == 0) {
        return BALLOON_KDF_D64_ERR_INVALID;
    }
    return BALLOON_KDF_D64_OK;
}
