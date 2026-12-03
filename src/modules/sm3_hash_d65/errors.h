#ifndef SM3_HASH_D65_ERRORS_H
#define SM3_HASH_D65_ERRORS_H

typedef enum sm3_hash_d65_err {
    SM3_HASH_D65_OK = 0,
    SM3_HASH_D65_ERR_NULL = -1,
    SM3_HASH_D65_ERR_BOUNDS = -2,
    SM3_HASH_D65_ERR_INVALID = -3,
    SM3_HASH_D65_ERR_OVERFLOW = -4,
    SM3_HASH_D65_ERR_INVARIANT = -5
} sm3_hash_d65_err_t;



static inline const char* sm3_hash_d65_err_str(sm3_hash_d65_err_t err) {
    switch (err) {
        case SM3_HASH_D65_OK: return "ok";
        case SM3_HASH_D65_ERR_NULL: return "null pointer supplied";
        case SM3_HASH_D65_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SM3_HASH_D65_ERR_INVALID: return "domain precondition violated";
        case SM3_HASH_D65_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SM3_HASH_D65_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SM3_HASH_D65_ERRORS_H */
