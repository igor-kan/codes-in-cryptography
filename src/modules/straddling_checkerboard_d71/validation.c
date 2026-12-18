#include "interface.h"

straddling_checkerboard_d71_err_t straddling_checkerboard_d71_validate_len(size_t n) {
    if (n == 0) {
        return STRADDLING_CHECKERBOARD_D71_ERR_INVALID;
    }
    return STRADDLING_CHECKERBOARD_D71_OK;
}
