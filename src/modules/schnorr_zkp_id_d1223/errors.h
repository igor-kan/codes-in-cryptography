#ifndef SCHNORR_ZKP_ID_D1223_ERRORS_H
#define SCHNORR_ZKP_ID_D1223_ERRORS_H

typedef enum schnorr_zkp_id_d1223_err {
    SCHNORR_ZKP_ID_D1223_OK = 0,
    SCHNORR_ZKP_ID_D1223_ERR_NULL = -1,
    SCHNORR_ZKP_ID_D1223_ERR_BOUNDS = -2,
    SCHNORR_ZKP_ID_D1223_ERR_INVALID = -3,
    SCHNORR_ZKP_ID_D1223_ERR_OVERFLOW = -4,
    SCHNORR_ZKP_ID_D1223_ERR_INVARIANT = -5
} schnorr_zkp_id_d1223_err_t;



static inline const char* schnorr_zkp_id_d1223_err_str(schnorr_zkp_id_d1223_err_t err) {
    switch (err) {
        case SCHNORR_ZKP_ID_D1223_OK: return "ok";
        case SCHNORR_ZKP_ID_D1223_ERR_NULL: return "null pointer supplied";
        case SCHNORR_ZKP_ID_D1223_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SCHNORR_ZKP_ID_D1223_ERR_INVALID: return "domain precondition violated";
        case SCHNORR_ZKP_ID_D1223_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SCHNORR_ZKP_ID_D1223_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SCHNORR_ZKP_ID_D1223_ERRORS_H */
