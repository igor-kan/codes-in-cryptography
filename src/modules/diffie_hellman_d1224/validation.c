#include "interface.h"

diffie_hellman_d1224_err_t diffie_hellman_d1224_validate_len(size_t n) {
    if (n == 0) {
        return DIFFIE_HELLMAN_D1224_ERR_INVALID;
    }
    return DIFFIE_HELLMAN_D1224_OK;
}
