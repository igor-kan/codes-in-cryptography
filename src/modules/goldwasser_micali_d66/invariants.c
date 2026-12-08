#include "interface.h"

goldwasser_micali_d66_err_t goldwasser_micali_d66_verify_guard(bool cond) {
    if (!cond) {
        return GOLDWASSER_MICALI_D66_ERR_INVARIANT;
    }
    return GOLDWASSER_MICALI_D66_OK;
}
