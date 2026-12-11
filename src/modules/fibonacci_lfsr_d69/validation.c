#include "interface.h"

fibonacci_lfsr_d69_err_t fibonacci_lfsr_d69_validate_len(size_t n) {
    if (n == 0) {
        return FIBONACCI_LFSR_D69_ERR_INVALID;
    }
    return FIBONACCI_LFSR_D69_OK;
}
