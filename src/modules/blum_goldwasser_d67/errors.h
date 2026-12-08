#ifndef BLUM_GOLDWASSER_D67_ERRORS_H
#define BLUM_GOLDWASSER_D67_ERRORS_H

typedef enum blum_goldwasser_d67_err {
    BLUM_GOLDWASSER_D67_OK = 0,
    BLUM_GOLDWASSER_D67_ERR_NULL = -1,
    BLUM_GOLDWASSER_D67_ERR_BOUNDS = -2,
    BLUM_GOLDWASSER_D67_ERR_INVALID = -3,
    BLUM_GOLDWASSER_D67_ERR_OVERFLOW = -4,
    BLUM_GOLDWASSER_D67_ERR_INVARIANT = -5
} blum_goldwasser_d67_err_t;



static inline const char* blum_goldwasser_d67_err_str(blum_goldwasser_d67_err_t err) {
    switch (err) {
        case BLUM_GOLDWASSER_D67_OK: return "ok";
        case BLUM_GOLDWASSER_D67_ERR_NULL: return "null pointer supplied";
        case BLUM_GOLDWASSER_D67_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BLUM_GOLDWASSER_D67_ERR_INVALID: return "domain precondition violated";
        case BLUM_GOLDWASSER_D67_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BLUM_GOLDWASSER_D67_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BLUM_GOLDWASSER_D67_ERRORS_H */
