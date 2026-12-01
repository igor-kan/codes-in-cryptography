#ifndef BALLOON_KDF_D64_ERRORS_H
#define BALLOON_KDF_D64_ERRORS_H

typedef enum balloon_kdf_d64_err {
    BALLOON_KDF_D64_OK = 0,
    BALLOON_KDF_D64_ERR_NULL = -1,
    BALLOON_KDF_D64_ERR_BOUNDS = -2,
    BALLOON_KDF_D64_ERR_INVALID = -3,
    BALLOON_KDF_D64_ERR_OVERFLOW = -4,
    BALLOON_KDF_D64_ERR_INVARIANT = -5
} balloon_kdf_d64_err_t;



static inline const char* balloon_kdf_d64_err_str(balloon_kdf_d64_err_t err) {
    switch (err) {
        case BALLOON_KDF_D64_OK: return "ok";
        case BALLOON_KDF_D64_ERR_NULL: return "null pointer supplied";
        case BALLOON_KDF_D64_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BALLOON_KDF_D64_ERR_INVALID: return "domain precondition violated";
        case BALLOON_KDF_D64_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BALLOON_KDF_D64_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BALLOON_KDF_D64_ERRORS_H */
