#include "interface.h"

asmuth_bloom_d66_err_t asmuth_bloom_d66_validate_len(size_t n) {
    if (n == 0) {
        return ASMUTH_BLOOM_D66_ERR_INVALID;
    }
    return ASMUTH_BLOOM_D66_OK;
}
