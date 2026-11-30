#include "interface.h"

bifid_period_d63_err_t bifid_period_d63_validate_len(size_t n) {
    if (n == 0) {
        return BIFID_PERIOD_D63_ERR_INVALID;
    }
    return BIFID_PERIOD_D63_OK;
}
