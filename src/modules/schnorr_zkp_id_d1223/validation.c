#include "interface.h"

schnorr_zkp_id_d1223_err_t schnorr_zkp_id_d1223_validate_len(size_t n) {
    if (n == 0) {
        return SCHNORR_ZKP_ID_D1223_ERR_INVALID;
    }
    return SCHNORR_ZKP_ID_D1223_OK;
}
