#include "interface.h"

winternitz_ots_d65_err_t winternitz_ots_d65_validate_len(size_t n) {
    if (n == 0) {
        return WINTERNITZ_OTS_D65_ERR_INVALID;
    }
    return WINTERNITZ_OTS_D65_OK;
}
