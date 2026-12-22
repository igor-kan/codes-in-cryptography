#include "interface.h"

homophonic_substitution_d72_err_t homophonic_substitution_d72_validate_len(size_t n) {
    if (n == 0) {
        return HOMOPHONIC_SUBSTITUTION_D72_ERR_INVALID;
    }
    return HOMOPHONIC_SUBSTITUTION_D72_OK;
}
