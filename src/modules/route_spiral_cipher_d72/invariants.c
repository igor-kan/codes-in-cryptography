#include "interface.h"

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_verify_guard(bool cond) {
    if (!cond) {
        return ROUTE_SPIRAL_CIPHER_D72_ERR_INVARIANT;
    }
    return ROUTE_SPIRAL_CIPHER_D72_OK;
}
