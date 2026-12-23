#include "interface.h"

jefferson_disk_d73_err_t jefferson_disk_d73_validate_len(size_t n) {
    if (n == 0) {
        return JEFFERSON_DISK_D73_ERR_INVALID;
    }
    return JEFFERSON_DISK_D73_OK;
}
