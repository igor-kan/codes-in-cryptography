#include "interface.h"

winternitz_ots_d65_err_t winternitz_ots_d65_verify_guard(bool cond) {
    if (!cond) {
        return WINTERNITZ_OTS_D65_ERR_INVARIANT;
    }
    return WINTERNITZ_OTS_D65_OK;
}
