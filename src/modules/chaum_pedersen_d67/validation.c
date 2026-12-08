#include "interface.h"

chaum_pedersen_d67_err_t chaum_pedersen_d67_validate_len(size_t n) {
    if (n == 0) {
        return CHAUM_PEDERSEN_D67_ERR_INVALID;
    }
    return CHAUM_PEDERSEN_D67_OK;
}
