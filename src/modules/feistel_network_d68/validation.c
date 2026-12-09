#include "interface.h"

feistel_network_d68_err_t feistel_network_d68_validate_len(size_t n) {
    if (n == 0) {
        return FEISTEL_NETWORK_D68_ERR_INVALID;
    }
    return FEISTEL_NETWORK_D68_OK;
}
