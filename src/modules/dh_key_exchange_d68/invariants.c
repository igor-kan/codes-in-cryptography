#include "interface.h"

dh_key_exchange_d68_err_t dh_key_exchange_d68_verify_guard(bool cond) {
    if (!cond) {
        return DH_KEY_EXCHANGE_D68_ERR_INVARIANT;
    }
    return DH_KEY_EXCHANGE_D68_OK;
}
