#include "interface.h"

benaloh_homomorphic_d67_err_t benaloh_homomorphic_d67_verify_guard(bool cond) {
    if (!cond) {
        return BENALOH_HOMOMORPHIC_D67_ERR_INVARIANT;
    }
    return BENALOH_HOMOMORPHIC_D67_OK;
}
