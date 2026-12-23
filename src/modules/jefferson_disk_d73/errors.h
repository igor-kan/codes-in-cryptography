#ifndef JEFFERSON_DISK_D73_ERRORS_H
#define JEFFERSON_DISK_D73_ERRORS_H

typedef enum jefferson_disk_d73_err {
    JEFFERSON_DISK_D73_OK = 0,
    JEFFERSON_DISK_D73_ERR_NULL = -1,
    JEFFERSON_DISK_D73_ERR_BOUNDS = -2,
    JEFFERSON_DISK_D73_ERR_INVALID = -3,
    JEFFERSON_DISK_D73_ERR_OVERFLOW = -4,
    JEFFERSON_DISK_D73_ERR_INVARIANT = -5
} jefferson_disk_d73_err_t;



static inline const char* jefferson_disk_d73_err_str(jefferson_disk_d73_err_t err) {
    switch (err) {
        case JEFFERSON_DISK_D73_OK: return "ok";
        case JEFFERSON_DISK_D73_ERR_NULL: return "null pointer supplied";
        case JEFFERSON_DISK_D73_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case JEFFERSON_DISK_D73_ERR_INVALID: return "domain precondition violated";
        case JEFFERSON_DISK_D73_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case JEFFERSON_DISK_D73_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* JEFFERSON_DISK_D73_ERRORS_H */
