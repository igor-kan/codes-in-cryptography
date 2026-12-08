#include "interface.h"

blum_goldwasser_d67_err_t blum_goldwasser_d67_validate_len(size_t n) {
    if (n == 0) {
        return BLUM_GOLDWASSER_D67_ERR_INVALID;
    }
    return BLUM_GOLDWASSER_D67_OK;
}
