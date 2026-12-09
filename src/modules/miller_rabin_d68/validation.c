#include "interface.h"

miller_rabin_d68_err_t miller_rabin_d68_validate_len(size_t n) {
    if (n == 0) {
        return MILLER_RABIN_D68_ERR_INVALID;
    }
    return MILLER_RABIN_D68_OK;
}
