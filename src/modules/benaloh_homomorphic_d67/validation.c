#include "interface.h"

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_validate_len(size_t n) {
    if (n == 0) {
        return BENALOH_HOMOMORPHIC_D67_ERR_INVALID;
    }
    return BENALOH_HOMOMORPHIC_D67_OK;
}
