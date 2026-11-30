#include "interface.h"

lamport_ots_sha256_d63_err_t lamport_ots_sha256_d63_validate_len(size_t n) {
    if (n == 0) {
        return LAMPORT_OTS_SHA256_D63_ERR_INVALID;
    }
    return LAMPORT_OTS_SHA256_D63_OK;
}
