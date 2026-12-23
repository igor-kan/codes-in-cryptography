#include "interface.h"

jefferson_disk_d73_err_t jefferson_disk_d73_verify_guard(bool cond) {
    if (!cond) {
        return JEFFERSON_DISK_D73_ERR_INVARIANT;
    }
    return JEFFERSON_DISK_D73_OK;
}
