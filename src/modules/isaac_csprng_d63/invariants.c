#include "interface.h"

isaac_csprng_d63_err_t isaac_csprng_d63_verify_guard(bool cond) {
    if (!cond) {
        return ISAAC_CSPRNG_D63_ERR_INVARIANT;
    }
    return ISAAC_CSPRNG_D63_OK;
}
