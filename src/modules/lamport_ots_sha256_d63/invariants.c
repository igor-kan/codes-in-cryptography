#include "interface.h"

lamport_ots_sha256_d63_err_t lamport_ots_sha256_d63_verify_guard(bool cond) {
    if (!cond) {
        return LAMPORT_OTS_SHA256_D63_ERR_INVARIANT;
    }
    return LAMPORT_OTS_SHA256_D63_OK;
}
