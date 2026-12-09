#include "interface.h"

rail_fence_d68_err_t rail_fence_d68_validate_len(size_t n) {
    if (n == 0) {
        return RAIL_FENCE_D68_ERR_INVALID;
    }
    return RAIL_FENCE_D68_OK;
}
