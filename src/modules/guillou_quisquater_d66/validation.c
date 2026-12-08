#include "interface.h"

guillou_quisquater_d66_err_t guillou_quisquater_d66_validate_len(size_t n) {
    if (n == 0) {
        return GUILLOU_QUISQUATER_D66_ERR_INVALID;
    }
    return GUILLOU_QUISQUATER_D66_OK;
}
