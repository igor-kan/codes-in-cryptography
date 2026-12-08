#include "interface.h"

chaum_pedersen_d67_err_t chaum_pedersen_d67_verify_guard(bool cond) {
    if (!cond) {
        return CHAUM_PEDERSEN_D67_ERR_INVARIANT;
    }
    return CHAUM_PEDERSEN_D67_OK;
}
