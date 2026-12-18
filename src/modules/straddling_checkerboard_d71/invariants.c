#include "interface.h"

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_verify_guard(bool cond) {
    if (!cond) {
        return STRADDLING_CHECKERBOARD_D71_ERR_INVARIANT;
    }
    return STRADDLING_CHECKERBOARD_D71_OK;
}
