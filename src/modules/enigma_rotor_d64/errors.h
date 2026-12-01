#ifndef ENIGMA_ROTOR_D64_ERRORS_H
#define ENIGMA_ROTOR_D64_ERRORS_H

typedef enum enigma_rotor_d64_err {
    ENIGMA_ROTOR_D64_OK = 0,
    ENIGMA_ROTOR_D64_ERR_NULL = -1,
    ENIGMA_ROTOR_D64_ERR_BOUNDS = -2,
    ENIGMA_ROTOR_D64_ERR_INVALID = -3,
    ENIGMA_ROTOR_D64_ERR_OVERFLOW = -4,
    ENIGMA_ROTOR_D64_ERR_INVARIANT = -5
} enigma_rotor_d64_err_t;



static inline const char* enigma_rotor_d64_err_str(enigma_rotor_d64_err_t err) {
    switch (err) {
        case ENIGMA_ROTOR_D64_OK: return "ok";
        case ENIGMA_ROTOR_D64_ERR_NULL: return "null pointer supplied";
        case ENIGMA_ROTOR_D64_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case ENIGMA_ROTOR_D64_ERR_INVALID: return "domain precondition violated";
        case ENIGMA_ROTOR_D64_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case ENIGMA_ROTOR_D64_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* ENIGMA_ROTOR_D64_ERRORS_H */
