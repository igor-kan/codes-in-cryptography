#include "interface.h"

diffie_hellman_d1224_err_t diffie_hellman_d1224_verify_guard(bool cond) {
    if (!cond) {
        return DIFFIE_HELLMAN_D1224_ERR_INVARIANT;
    }
    return DIFFIE_HELLMAN_D1224_OK;
}
