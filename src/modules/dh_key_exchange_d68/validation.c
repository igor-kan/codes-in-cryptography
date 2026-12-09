#include "interface.h"

dh_key_exchange_d68_err_t dh_key_exchange_d68_validate_len(size_t n) {
    if (n == 0) {
        return DH_KEY_EXCHANGE_D68_ERR_INVALID;
    }
    return DH_KEY_EXCHANGE_D68_OK;
}
