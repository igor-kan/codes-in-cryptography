#ifndef SHA256_COMPRESS_D1223_ERRORS_H
#define SHA256_COMPRESS_D1223_ERRORS_H

typedef enum sha256_compress_d1223_err {
    SHA256_COMPRESS_D1223_OK = 0,
    SHA256_COMPRESS_D1223_ERR_NULL = -1,
    SHA256_COMPRESS_D1223_ERR_BOUNDS = -2,
    SHA256_COMPRESS_D1223_ERR_INVALID = -3,
    SHA256_COMPRESS_D1223_ERR_OVERFLOW = -4,
    SHA256_COMPRESS_D1223_ERR_INVARIANT = -5
} sha256_compress_d1223_err_t;



static inline const char* sha256_compress_d1223_err_str(sha256_compress_d1223_err_t err) {
    switch (err) {
        case SHA256_COMPRESS_D1223_OK: return "ok";
        case SHA256_COMPRESS_D1223_ERR_NULL: return "null pointer supplied";
        case SHA256_COMPRESS_D1223_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SHA256_COMPRESS_D1223_ERR_INVALID: return "domain precondition violated";
        case SHA256_COMPRESS_D1223_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SHA256_COMPRESS_D1223_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SHA256_COMPRESS_D1223_ERRORS_H */
