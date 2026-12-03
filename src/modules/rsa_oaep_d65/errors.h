#ifndef RSA_OAEP_D65_ERRORS_H
#define RSA_OAEP_D65_ERRORS_H

typedef enum rsa_oaep_d65_err {
    RSA_OAEP_D65_OK = 0,
    RSA_OAEP_D65_ERR_NULL = -1,
    RSA_OAEP_D65_ERR_BOUNDS = -2,
    RSA_OAEP_D65_ERR_INVALID = -3,
    RSA_OAEP_D65_ERR_OVERFLOW = -4,
    RSA_OAEP_D65_ERR_INVARIANT = -5
} rsa_oaep_d65_err_t;



static inline const char* rsa_oaep_d65_err_str(rsa_oaep_d65_err_t err) {
    switch (err) {
        case RSA_OAEP_D65_OK: return "ok";
        case RSA_OAEP_D65_ERR_NULL: return "null pointer supplied";
        case RSA_OAEP_D65_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case RSA_OAEP_D65_ERR_INVALID: return "domain precondition violated";
        case RSA_OAEP_D65_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case RSA_OAEP_D65_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* RSA_OAEP_D65_ERRORS_H */
