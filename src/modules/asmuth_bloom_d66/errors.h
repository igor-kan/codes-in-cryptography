#ifndef ASMUTH_BLOOM_D66_ERRORS_H
#define ASMUTH_BLOOM_D66_ERRORS_H

typedef enum asmuth_bloom_d66_err {
    ASMUTH_BLOOM_D66_OK = 0,
    ASMUTH_BLOOM_D66_ERR_NULL = -1,
    ASMUTH_BLOOM_D66_ERR_BOUNDS = -2,
    ASMUTH_BLOOM_D66_ERR_INVALID = -3,
    ASMUTH_BLOOM_D66_ERR_OVERFLOW = -4,
    ASMUTH_BLOOM_D66_ERR_INVARIANT = -5
} asmuth_bloom_d66_err_t;



static inline const char* asmuth_bloom_d66_err_str(asmuth_bloom_d66_err_t err) {
    switch (err) {
        case ASMUTH_BLOOM_D66_OK: return "ok";
        case ASMUTH_BLOOM_D66_ERR_NULL: return "null pointer supplied";
        case ASMUTH_BLOOM_D66_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ASMUTH_BLOOM_D66_ERR_INVALID: return "domain precondition violated";
        case ASMUTH_BLOOM_D66_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ASMUTH_BLOOM_D66_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ASMUTH_BLOOM_D66_ERRORS_H */
