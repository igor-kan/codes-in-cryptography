#ifndef STRADDLING_CHECKERBOARD_D71_ERRORS_H
#define STRADDLING_CHECKERBOARD_D71_ERRORS_H

typedef enum straddling_checkerboard_d71_err {
    STRADDLING_CHECKERBOARD_D71_OK = 0,
    STRADDLING_CHECKERBOARD_D71_ERR_NULL = -1,
    STRADDLING_CHECKERBOARD_D71_ERR_BOUNDS = -2,
    STRADDLING_CHECKERBOARD_D71_ERR_INVALID = -3,
    STRADDLING_CHECKERBOARD_D71_ERR_OVERFLOW = -4,
    STRADDLING_CHECKERBOARD_D71_ERR_INVARIANT = -5
} straddling_checkerboard_d71_err_t;



static inline const char* straddling_checkerboard_d71_err_str(straddling_checkerboard_d71_err_t err) {
    switch (err) {
        case STRADDLING_CHECKERBOARD_D71_OK: return "ok";
        case STRADDLING_CHECKERBOARD_D71_ERR_NULL: return "null pointer supplied";
        case STRADDLING_CHECKERBOARD_D71_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case STRADDLING_CHECKERBOARD_D71_ERR_INVALID: return "domain precondition violated";
        case STRADDLING_CHECKERBOARD_D71_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case STRADDLING_CHECKERBOARD_D71_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* STRADDLING_CHECKERBOARD_D71_ERRORS_H */
