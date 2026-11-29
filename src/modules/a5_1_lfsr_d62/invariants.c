#include "interface.h"

a5_1_lfsr_d62_err_t a5_1_lfsr_d62_verify_guard(bool cond) {
    if (!cond) {
        return A5_1_LFSR_D62_ERR_INVARIANT;
    }
    return A5_1_LFSR_D62_OK;
}
