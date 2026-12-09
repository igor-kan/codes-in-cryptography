#ifndef DH_KEY_EXCHANGE_D68_ERRORS_H
#define DH_KEY_EXCHANGE_D68_ERRORS_H

typedef enum dh_key_exchange_d68_err {
    DH_KEY_EXCHANGE_D68_OK = 0,
    DH_KEY_EXCHANGE_D68_ERR_NULL = -1,
    DH_KEY_EXCHANGE_D68_ERR_BOUNDS = -2,
    DH_KEY_EXCHANGE_D68_ERR_INVALID = -3,
    DH_KEY_EXCHANGE_D68_ERR_OVERFLOW = -4,
    DH_KEY_EXCHANGE_D68_ERR_INVARIANT = -5
} dh_key_exchange_d68_err_t;



static inline const char* dh_key_exchange_d68_err_str(dh_key_exchange_d68_err_t err) {
    switch (err) {
        case DH_KEY_EXCHANGE_D68_OK: return "ok";
        case DH_KEY_EXCHANGE_D68_ERR_NULL: return "null pointer supplied";
        case DH_KEY_EXCHANGE_D68_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case DH_KEY_EXCHANGE_D68_ERR_INVALID: return "domain precondition violated";
        case DH_KEY_EXCHANGE_D68_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case DH_KEY_EXCHANGE_D68_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* DH_KEY_EXCHANGE_D68_ERRORS_H */
