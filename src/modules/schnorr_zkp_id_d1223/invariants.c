#include "interface.h"

schnorr_zkp_id_d1223_err_t schnorr_zkp_id_d1223_verify_guard(bool cond) {
    if (!cond) {
        return SCHNORR_ZKP_ID_D1223_ERR_INVARIANT;
    }
    return SCHNORR_ZKP_ID_D1223_OK;
}
