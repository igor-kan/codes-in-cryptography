#include "interface.h"

miller_rabin_d68_err_t miller_rabin_d68_verify_guard(bool cond) {
    if (!cond) {
        return MILLER_RABIN_D68_ERR_INVARIANT;
    }
    return MILLER_RABIN_D68_OK;
}
