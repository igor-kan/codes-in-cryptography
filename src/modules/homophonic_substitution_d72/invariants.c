#include "interface.h"

homophonic_substitution_d72_err_t homophonic_substitution_d72_verify_guard(bool cond) {
    if (!cond) {
        return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVARIANT;
    }
    return HOMOPHONIC_SUBSTITUTION_D72_OK;
}
