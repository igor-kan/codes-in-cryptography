#ifndef CHAOCIPHER_D73_ERRORS_H
#define CHAOCIPHER_D73_ERRORS_H

typedef enum chaocipher_d73_err {
    CHAOCIPHER_D73_OK = 0,
    CHAOCIPHER_D73_ERR_NULL = -1,
    CHAOCIPHER_D73_ERR_BOUNDS = -2,
    CHAOCIPHER_D73_ERR_INVALID = -3,
    CHAOCIPHER_D73_ERR_OVERFLOW = -4,
    CHAOCIPHER_D73_ERR_INVARIANT = -5
} chaocipher_d73_err_t;



static inline const char* chaocipher_d73_err_str(chaocipher_d73_err_t err) {
    switch (err) {
        case CHAOCIPHER_D73_OK: return "ok";
        case CHAOCIPHER_D73_ERR_NULL: return "null pointer supplied";
        case CHAOCIPHER_D73_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case CHAOCIPHER_D73_ERR_INVALID: return "domain precondition violated";
        case CHAOCIPHER_D73_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case CHAOCIPHER_D73_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* CHAOCIPHER_D73_ERRORS_H */
