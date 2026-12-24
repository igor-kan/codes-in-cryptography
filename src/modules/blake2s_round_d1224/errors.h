#ifndef BLAKE2S_ROUND_D1224_ERRORS_H
#define BLAKE2S_ROUND_D1224_ERRORS_H

typedef enum blake2s_round_d1224_err {
    BLAKE2S_ROUND_D1224_OK = 0,
    BLAKE2S_ROUND_D1224_ERR_NULL = -1,
    BLAKE2S_ROUND_D1224_ERR_BOUNDS = -2,
    BLAKE2S_ROUND_D1224_ERR_INVALID = -3,
    BLAKE2S_ROUND_D1224_ERR_OVERFLOW = -4,
    BLAKE2S_ROUND_D1224_ERR_INVARIANT = -5
} blake2s_round_d1224_err_t;



static inline const char* blake2s_round_d1224_err_str(blake2s_round_d1224_err_t err) {
    switch (err) {
        case BLAKE2S_ROUND_D1224_OK: return "ok";
        case BLAKE2S_ROUND_D1224_ERR_NULL: return "null pointer supplied";
        case BLAKE2S_ROUND_D1224_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BLAKE2S_ROUND_D1224_ERR_INVALID: return "domain precondition violated";
        case BLAKE2S_ROUND_D1224_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BLAKE2S_ROUND_D1224_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BLAKE2S_ROUND_D1224_ERRORS_H */
