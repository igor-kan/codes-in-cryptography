#include "interface.h"

guillou_quisquater_d66_err_t guillou_quisquater_d66_verify_guard(bool cond) {
    if (!cond) {
        return GUILLOU_QUISQUATER_D66_ERR_INVARIANT;
    }
    return GUILLOU_QUISQUATER_D66_OK;
}
