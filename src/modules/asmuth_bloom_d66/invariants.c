#include "interface.h"

asmuth_bloom_d66_err_t asmuth_bloom_d66_verify_guard(bool cond) {
    if (!cond) {
        return ASMUTH_BLOOM_D66_ERR_INVARIANT;
    }
    return ASMUTH_BLOOM_D66_OK;
}
