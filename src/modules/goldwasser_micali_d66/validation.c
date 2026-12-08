#include "interface.h"

goldwasser_micali_d66_err_t goldwasser_micali_d66_validate_len(size_t n) {
    if (n == 0) {
        return GOLDWASSER_MICALI_D66_ERR_INVALID;
    }
    return GOLDWASSER_MICALI_D66_OK;
}
