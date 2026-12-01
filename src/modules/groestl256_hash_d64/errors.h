#ifndef GROESTL256_HASH_D64_ERRORS_H
#define GROESTL256_HASH_D64_ERRORS_H

typedef enum groestl256_hash_d64_err {
    GROESTL256_HASH_D64_OK = 0,
    GROESTL256_HASH_D64_ERR_NULL = -1,
    GROESTL256_HASH_D64_ERR_BOUNDS = -2,
    GROESTL256_HASH_D64_ERR_INVALID = -3,
    GROESTL256_HASH_D64_ERR_OVERFLOW = -4,
    GROESTL256_HASH_D64_ERR_INVARIANT = -5
} groestl256_hash_d64_err_t;



static inline const char* groestl256_hash_d64_err_str(groestl256_hash_d64_err_t err) {
    switch (err) {
        case GROESTL256_HASH_D64_OK: return "ok";
        case GROESTL256_HASH_D64_ERR_NULL: return "null pointer supplied";
        case GROESTL256_HASH_D64_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case GROESTL256_HASH_D64_ERR_INVALID: return "domain precondition violated";
        case GROESTL256_HASH_D64_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case GROESTL256_HASH_D64_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* GROESTL256_HASH_D64_ERRORS_H */
