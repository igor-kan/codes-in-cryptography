#include "interface.h"

blum_goldwasser_d67_err_t blum_goldwasser_d67_verify_guard(bool cond) {
    if (!cond) {
        return BLUM_GOLDWASSER_D67_ERR_INVARIANT;
    }
    return BLUM_GOLDWASSER_D67_OK;
}
