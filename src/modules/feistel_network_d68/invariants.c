#include "interface.h"

feistel_network_d68_err_t feistel_network_d68_verify_guard(bool cond) {
    if (!cond) {
        return FEISTEL_NETWORK_D68_ERR_INVARIANT;
    }
    return FEISTEL_NETWORK_D68_OK;
}
