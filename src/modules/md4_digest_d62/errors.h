#ifndef MD4_DIGEST_D62_ERRORS_H
#define MD4_DIGEST_D62_ERRORS_H

typedef enum md4_digest_d62_err {
    MD4_DIGEST_D62_OK = 0,
    MD4_DIGEST_D62_ERR_NULL = -1,
    MD4_DIGEST_D62_ERR_BOUNDS = -2,
    MD4_DIGEST_D62_ERR_INVALID = -3,
    MD4_DIGEST_D62_ERR_OVERFLOW = -4,
    MD4_DIGEST_D62_ERR_INVARIANT = -5
} md4_digest_d62_err_t;



static inline const char* md4_digest_d62_err_str(md4_digest_d62_err_t err) {
    switch (err) {
        case MD4_DIGEST_D62_OK: return "ok";
        case MD4_DIGEST_D62_ERR_NULL: return "null pointer supplied";
        case MD4_DIGEST_D62_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case MD4_DIGEST_D62_ERR_INVALID: return "domain precondition violated";
        case MD4_DIGEST_D62_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case MD4_DIGEST_D62_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* MD4_DIGEST_D62_ERRORS_H */
