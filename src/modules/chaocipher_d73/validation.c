#include "interface.h"

chaocipher_d73_err_t chaocipher_d73_validate_len(size_t n) {
    if (n == 0) {
        return CHAOCIPHER_D73_ERR_INVALID;
    }
    return CHAOCIPHER_D73_OK;
}
