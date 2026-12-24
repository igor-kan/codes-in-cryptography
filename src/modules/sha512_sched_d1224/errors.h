#ifndef SHA512_SCHED_D1224_ERRORS_H
#define SHA512_SCHED_D1224_ERRORS_H

typedef enum sha512_sched_d1224_err {
    SHA512_SCHED_D1224_OK = 0,
    SHA512_SCHED_D1224_ERR_NULL = -1,
    SHA512_SCHED_D1224_ERR_BOUNDS = -2,
    SHA512_SCHED_D1224_ERR_INVALID = -3,
    SHA512_SCHED_D1224_ERR_OVERFLOW = -4,
    SHA512_SCHED_D1224_ERR_INVARIANT = -5
} sha512_sched_d1224_err_t;



static inline const char* sha512_sched_d1224_err_str(sha512_sched_d1224_err_t err) {
    switch (err) {
        case SHA512_SCHED_D1224_OK: return "ok";
        case SHA512_SCHED_D1224_ERR_NULL: return "null pointer supplied";
        case SHA512_SCHED_D1224_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case SHA512_SCHED_D1224_ERR_INVALID: return "domain precondition violated";
        case SHA512_SCHED_D1224_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case SHA512_SCHED_D1224_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* SHA512_SCHED_D1224_ERRORS_H */
