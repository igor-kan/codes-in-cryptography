#ifndef ASCON_PERM_D1223_ERRORS_H
#define ASCON_PERM_D1223_ERRORS_H

typedef enum ascon_perm_d1223_err {
    ASCON_PERM_D1223_OK = 0,
    ASCON_PERM_D1223_ERR_NULL = -1,
    ASCON_PERM_D1223_ERR_BOUNDS = -2,
    ASCON_PERM_D1223_ERR_INVALID = -3,
    ASCON_PERM_D1223_ERR_OVERFLOW = -4,
    ASCON_PERM_D1223_ERR_INVARIANT = -5
} ascon_perm_d1223_err_t;



static inline const char* ascon_perm_d1223_err_str(ascon_perm_d1223_err_t err) {
    switch (err) {
        case ASCON_PERM_D1223_OK: return "ok";
        case ASCON_PERM_D1223_ERR_NULL: return "null pointer supplied";
        case ASCON_PERM_D1223_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ASCON_PERM_D1223_ERR_INVALID: return "domain precondition violated";
        case ASCON_PERM_D1223_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ASCON_PERM_D1223_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ASCON_PERM_D1223_ERRORS_H */
