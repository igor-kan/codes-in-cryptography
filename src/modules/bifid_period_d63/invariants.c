#include "interface.h"

bifid_period_d63_err_t bifid_period_d63_verify_guard(bool cond) {
    if (!cond) {
        return BIFID_PERIOD_D63_ERR_INVARIANT;
    }
    return BIFID_PERIOD_D63_OK;
}
