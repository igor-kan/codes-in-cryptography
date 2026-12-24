#ifndef DIFFIE_HELLMAN_D1224_ERRORS_H
#define DIFFIE_HELLMAN_D1224_ERRORS_H

typedef enum diffie_hellman_d1224_err {
    DIFFIE_HELLMAN_D1224_OK = 0,
    DIFFIE_HELLMAN_D1224_ERR_NULL = -1,
    DIFFIE_HELLMAN_D1224_ERR_BOUNDS = -2,
    DIFFIE_HELLMAN_D1224_ERR_INVALID = -3,
    DIFFIE_HELLMAN_D1224_ERR_OVERFLOW = -4,
    DIFFIE_HELLMAN_D1224_ERR_INVARIANT = -5
} diffie_hellman_d1224_err_t;



static inline const char* diffie_hellman_d1224_err_str(diffie_hellman_d1224_err_t err) {
    switch (err) {
        case DIFFIE_HELLMAN_D1224_OK: return "ok";
        case DIFFIE_HELLMAN_D1224_ERR_NULL: return "null pointer supplied";
        case DIFFIE_HELLMAN_D1224_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case DIFFIE_HELLMAN_D1224_ERR_INVALID: return "domain precondition violated";
        case DIFFIE_HELLMAN_D1224_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case DIFFIE_HELLMAN_D1224_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* DIFFIE_HELLMAN_D1224_ERRORS_H */
