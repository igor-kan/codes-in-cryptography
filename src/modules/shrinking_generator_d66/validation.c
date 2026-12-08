#include "interface.h"

shrinking_generator_d66_err_t shrinking_generator_d66_validate_len(size_t n) {
    if (n == 0) {
        return SHRINKING_GENERATOR_D66_ERR_INVALID;
    }
    return SHRINKING_GENERATOR_D66_OK;
}
