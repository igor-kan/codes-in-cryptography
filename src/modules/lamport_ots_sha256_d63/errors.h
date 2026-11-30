#ifndef LAMPORT_OTS_SHA256_D63_ERRORS_H
#define LAMPORT_OTS_SHA256_D63_ERRORS_H

typedef enum lamport_ots_sha256_d63_err {
    LAMPORT_OTS_SHA256_D63_OK = 0,
    LAMPORT_OTS_SHA256_D63_ERR_NULL = -1,
    LAMPORT_OTS_SHA256_D63_ERR_BOUNDS = -2,
    LAMPORT_OTS_SHA256_D63_ERR_INVALID = -3,
    LAMPORT_OTS_SHA256_D63_ERR_OVERFLOW = -4,
    LAMPORT_OTS_SHA256_D63_ERR_INVARIANT = -5
} lamport_ots_sha256_d63_err_t;



static inline const char* lamport_ots_sha256_d63_err_str(lamport_ots_sha256_d63_err_t err) {
    switch (err) {
        case LAMPORT_OTS_SHA256_D63_OK: return "ok";
        case LAMPORT_OTS_SHA256_D63_ERR_NULL: return "null pointer supplied";
        case LAMPORT_OTS_SHA256_D63_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case LAMPORT_OTS_SHA256_D63_ERR_INVALID: return "domain precondition violated";
        case LAMPORT_OTS_SHA256_D63_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case LAMPORT_OTS_SHA256_D63_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* LAMPORT_OTS_SHA256_D63_ERRORS_H */
