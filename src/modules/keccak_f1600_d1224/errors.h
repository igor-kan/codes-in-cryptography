#ifndef KECCAK_F1600_D1224_ERRORS_H
#define KECCAK_F1600_D1224_ERRORS_H

typedef enum keccak_f1600_d1224_err {
    KECCAK_F1600_D1224_OK = 0,
    KECCAK_F1600_D1224_ERR_NULL = -1,
    KECCAK_F1600_D1224_ERR_BOUNDS = -2,
    KECCAK_F1600_D1224_ERR_INVALID = -3,
    KECCAK_F1600_D1224_ERR_OVERFLOW = -4,
    KECCAK_F1600_D1224_ERR_INVARIANT = -5
} keccak_f1600_d1224_err_t;



static inline const char* keccak_f1600_d1224_err_str(keccak_f1600_d1224_err_t err) {
    switch (err) {
        case KECCAK_F1600_D1224_OK: return "ok";
        case KECCAK_F1600_D1224_ERR_NULL: return "null pointer supplied";
        case KECCAK_F1600_D1224_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case KECCAK_F1600_D1224_ERR_INVALID: return "domain precondition violated";
        case KECCAK_F1600_D1224_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case KECCAK_F1600_D1224_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* KECCAK_F1600_D1224_ERRORS_H */
