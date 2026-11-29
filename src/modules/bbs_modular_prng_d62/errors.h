#ifndef BBS_MODULAR_PRNG_D62_ERRORS_H
#define BBS_MODULAR_PRNG_D62_ERRORS_H

typedef enum bbs_modular_prng_d62_err {
    BBS_MODULAR_PRNG_D62_OK = 0,
    BBS_MODULAR_PRNG_D62_ERR_NULL = -1,
    BBS_MODULAR_PRNG_D62_ERR_BOUNDS = -2,
    BBS_MODULAR_PRNG_D62_ERR_INVALID = -3,
    BBS_MODULAR_PRNG_D62_ERR_OVERFLOW = -4,
    BBS_MODULAR_PRNG_D62_ERR_INVARIANT = -5
} bbs_modular_prng_d62_err_t;



static inline const char* bbs_modular_prng_d62_err_str(bbs_modular_prng_d62_err_t err) {
    switch (err) {
        case BBS_MODULAR_PRNG_D62_OK: return "ok";
        case BBS_MODULAR_PRNG_D62_ERR_NULL: return "null pointer supplied";
        case BBS_MODULAR_PRNG_D62_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case BBS_MODULAR_PRNG_D62_ERR_INVALID: return "domain precondition violated";
        case BBS_MODULAR_PRNG_D62_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case BBS_MODULAR_PRNG_D62_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* BBS_MODULAR_PRNG_D62_ERRORS_H */
