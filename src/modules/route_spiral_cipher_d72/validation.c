#include "interface.h"

route_spiral_cipher_d72_err_t route_spiral_cipher_d72_validate_len(size_t n) {
    if (n == 0) {
        return ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID;
    }
    return ROUTE_SPIRAL_CIPHER_D72_OK;
}
