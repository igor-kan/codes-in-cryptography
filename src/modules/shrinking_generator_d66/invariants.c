#include "interface.h"

shrinking_generator_d66_err_t shrinking_generator_d66_verify_guard(bool cond) {
    if (!cond) {
        return SHRINKING_GENERATOR_D66_ERR_INVARIANT;
    }
    return SHRINKING_GENERATOR_D66_OK;
}
