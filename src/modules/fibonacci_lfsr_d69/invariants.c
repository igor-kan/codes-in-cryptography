#include "interface.h"

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_verify_guard(bool cond) {
    if (!cond) {
        return FIBONACCI_LFSR_D69_ERR_INVARIANT;
    }
    return FIBONACCI_LFSR_D69_OK;
}
