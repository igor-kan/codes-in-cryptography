#include "interface.h"

isaac_csprng_d63_err_t isaac_csprng_d63_validate_len(size_t n) {
    if (n == 0) {
        return ISAAC_CSPRNG_D63_ERR_INVALID;
    }
    return ISAAC_CSPRNG_D63_OK;
}
