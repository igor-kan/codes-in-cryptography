#ifndef CMAC_AES128_D62_ERRORS_H
#define CMAC_AES128_D62_ERRORS_H

typedef enum cmac_aes128_d62_err {
    CMAC_AES128_D62_OK = 0,
    CMAC_AES128_D62_ERR_NULL = -1,
    CMAC_AES128_D62_ERR_BOUNDS = -2,
    CMAC_AES128_D62_ERR_INVALID = -3,
    CMAC_AES128_D62_ERR_OVERFLOW = -4,
    CMAC_AES128_D62_ERR_INVARIANT = -5
} cmac_aes128_d62_err_t;



static inline const char* cmac_aes128_d62_err_str(cmac_aes128_d62_err_t err) {
    switch (err) {
        case CMAC_AES128_D62_OK: return "ok";
        case CMAC_AES128_D62_ERR_NULL: return "null pointer supplied";
        case CMAC_AES128_D62_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case CMAC_AES128_D62_ERR_INVALID: return "domain precondition violated";
        case CMAC_AES128_D62_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case CMAC_AES128_D62_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* CMAC_AES128_D62_ERRORS_H */
