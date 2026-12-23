#include "interface.h"

chaocipher_d73_err_t chaocipher_d73_verify_guard(bool cond) {
    if (!cond) {
        return CHAOCIPHER_D73_ERR_INVARIANT;
    }
    return CHAOCIPHER_D73_OK;
}
