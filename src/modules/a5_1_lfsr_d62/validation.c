#include "interface.h"

a5_1_lfsr_d62_err_t a5_1_lfsr_d62_validate_len(size_t n) {
    if (n == 0) {
        return A5_1_LFSR_D62_ERR_INVALID;
    }
    return A5_1_LFSR_D62_OK;
}
