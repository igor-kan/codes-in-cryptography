#ifndef PLAYFAIR_DIGRAPH_D63_ERRORS_H
#define PLAYFAIR_DIGRAPH_D63_ERRORS_H

typedef enum playfair_digraph_d63_err {
    PLAYFAIR_DIGRAPH_D63_OK = 0,
    PLAYFAIR_DIGRAPH_D63_ERR_NULL = -1,
    PLAYFAIR_DIGRAPH_D63_ERR_BOUNDS = -2,
    PLAYFAIR_DIGRAPH_D63_ERR_INVALID = -3,
    PLAYFAIR_DIGRAPH_D63_ERR_OVERFLOW = -4,
    PLAYFAIR_DIGRAPH_D63_ERR_INVARIANT = -5
} playfair_digraph_d63_err_t;



static inline const char* playfair_digraph_d63_err_str(playfair_digraph_d63_err_t err) {
    switch (err) {
        case PLAYFAIR_DIGRAPH_D63_OK: return "ok";
        case PLAYFAIR_DIGRAPH_D63_ERR_NULL: return "null pointer supplied";
        case PLAYFAIR_DIGRAPH_D63_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case PLAYFAIR_DIGRAPH_D63_ERR_INVALID: return "domain precondition violated";
        case PLAYFAIR_DIGRAPH_D63_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case PLAYFAIR_DIGRAPH_D63_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* PLAYFAIR_DIGRAPH_D63_ERRORS_H */
