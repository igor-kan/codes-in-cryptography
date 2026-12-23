#ifndef RSA_CRT_MODEXP_D1223_ERRORS_H
#define RSA_CRT_MODEXP_D1223_ERRORS_H

typedef enum rsa_crt_modexp_d1223_err {
    RSA_CRT_MODEXP_D1223_OK = 0,
    RSA_CRT_MODEXP_D1223_ERR_NULL = -1,
    RSA_CRT_MODEXP_D1223_ERR_BOUNDS = -2,
    RSA_CRT_MODEXP_D1223_ERR_INVALID = -3,
    RSA_CRT_MODEXP_D1223_ERR_OVERFLOW = -4,
    RSA_CRT_MODEXP_D1223_ERR_INVARIANT = -5
} rsa_crt_modexp_d1223_err_t;



static inline const char* rsa_crt_modexp_d1223_err_str(rsa_crt_modexp_d1223_err_t err) {
    switch (err) {
        case RSA_CRT_MODEXP_D1223_OK: return "ok";
        case RSA_CRT_MODEXP_D1223_ERR_NULL: return "null pointer supplied";
        case RSA_CRT_MODEXP_D1223_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case RSA_CRT_MODEXP_D1223_ERR_INVALID: return "domain precondition violated";
        case RSA_CRT_MODEXP_D1223_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case RSA_CRT_MODEXP_D1223_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* RSA_CRT_MODEXP_D1223_ERRORS_H */
