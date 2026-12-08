#ifndef GUILLOU_QUISQUATER_D66_ERRORS_H
#define GUILLOU_QUISQUATER_D66_ERRORS_H

typedef enum guillou_quisquater_d66_err {
    GUILLOU_QUISQUATER_D66_OK = 0,
    GUILLOU_QUISQUATER_D66_ERR_NULL = -1,
    GUILLOU_QUISQUATER_D66_ERR_BOUNDS = -2,
    GUILLOU_QUISQUATER_D66_ERR_INVALID = -3,
    GUILLOU_QUISQUATER_D66_ERR_OVERFLOW = -4,
    GUILLOU_QUISQUATER_D66_ERR_INVARIANT = -5
} guillou_quisquater_d66_err_t;



static inline const char* guillou_quisquater_d66_err_str(guillou_quisquater_d66_err_t err) {
    switch (err) {
        case GUILLOU_QUISQUATER_D66_OK: return "ok";
        case GUILLOU_QUISQUATER_D66_ERR_NULL: return "null pointer supplied";
        case GUILLOU_QUISQUATER_D66_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case GUILLOU_QUISQUATER_D66_ERR_INVALID: return "domain precondition violated";
        case GUILLOU_QUISQUATER_D66_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case GUILLOU_QUISQUATER_D66_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* GUILLOU_QUISQUATER_D66_ERRORS_H */
