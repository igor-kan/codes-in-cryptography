#ifndef GOLDWASSER_MICALI_D66_ERRORS_H
#define GOLDWASSER_MICALI_D66_ERRORS_H

typedef enum goldwasser_micali_d66_err {
    GOLDWASSER_MICALI_D66_OK = 0,
    GOLDWASSER_MICALI_D66_ERR_NULL = -1,
    GOLDWASSER_MICALI_D66_ERR_BOUNDS = -2,
    GOLDWASSER_MICALI_D66_ERR_INVALID = -3,
    GOLDWASSER_MICALI_D66_ERR_OVERFLOW = -4,
    GOLDWASSER_MICALI_D66_ERR_INVARIANT = -5
} goldwasser_micali_d66_err_t;



static inline const char* goldwasser_micali_d66_err_str(goldwasser_micali_d66_err_t err) {
    switch (err) {
        case GOLDWASSER_MICALI_D66_OK: return "ok";
        case GOLDWASSER_MICALI_D66_ERR_NULL: return "null pointer supplied";
        case GOLDWASSER_MICALI_D66_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case GOLDWASSER_MICALI_D66_ERR_INVALID: return "domain precondition violated";
        case GOLDWASSER_MICALI_D66_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case GOLDWASSER_MICALI_D66_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* GOLDWASSER_MICALI_D66_ERRORS_H */
