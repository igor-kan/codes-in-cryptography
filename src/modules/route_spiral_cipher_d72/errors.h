#ifndef ROUTE_SPIRAL_CIPHER_D72_ERRORS_H
#define ROUTE_SPIRAL_CIPHER_D72_ERRORS_H

typedef enum route_spiral_cipher_d72_err {
    ROUTE_SPIRAL_CIPHER_D72_OK = 0,
    ROUTE_SPIRAL_CIPHER_D72_ERR_NULL = -1,
    ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS = -2,
    ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID = -3,
    ROUTE_SPIRAL_CIPHER_D72_ERR_OVERFLOW = -4,
    ROUTE_SPIRAL_CIPHER_D72_ERR_INVARIANT = -5
} route_spiral_cipher_d72_err_t;



static inline const char* route_spiral_cipher_d72_err_str(route_spiral_cipher_d72_err_t err) {
    switch (err) {
        case ROUTE_SPIRAL_CIPHER_D72_OK: return "ok";
        case ROUTE_SPIRAL_CIPHER_D72_ERR_NULL: return "null pointer supplied";
        case ROUTE_SPIRAL_CIPHER_D72_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ROUTE_SPIRAL_CIPHER_D72_ERR_INVALID: return "domain precondition violated";
        case ROUTE_SPIRAL_CIPHER_D72_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ROUTE_SPIRAL_CIPHER_D72_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ROUTE_SPIRAL_CIPHER_D72_ERRORS_H */
