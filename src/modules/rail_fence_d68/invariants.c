#include "interface.h"

rail_fence_d68_err_t rail_fence_d68_verify_guard(bool cond) {
    if (!cond) {
        return RAIL_FENCE_D68_ERR_INVARIANT;
    }
    return RAIL_FENCE_D68_OK;
}
