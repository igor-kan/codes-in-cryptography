#ifndef FOURSQUARE_CIPHER_D69_ERRORS_H
#define FOURSQUARE_CIPHER_D69_ERRORS_H

typedef enum foursquare_cipher_d69_err {
    FOURSQUARE_CIPHER_D69_OK = 0,
    FOURSQUARE_CIPHER_D69_ERR_NULL = -1,
    FOURSQUARE_CIPHER_D69_ERR_BOUNDS = -2,
    FOURSQUARE_CIPHER_D69_ERR_INVALID = -3,
    FOURSQUARE_CIPHER_D69_ERR_OVERFLOW = -4,
    FOURSQUARE_CIPHER_D69_ERR_INVARIANT = -5
} foursquare_cipher_d69_err_t;



static inline const char* foursquare_cipher_d69_err_str(foursquare_cipher_d69_err_t err) {
    switch (err) {
        case FOURSQUARE_CIPHER_D69_OK: return "ok";
        case FOURSQUARE_CIPHER_D69_ERR_NULL: return "null pointer supplied";
        case FOURSQUARE_CIPHER_D69_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case FOURSQUARE_CIPHER_D69_ERR_INVALID: return "domain precondition violated";
        case FOURSQUARE_CIPHER_D69_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case FOURSQUARE_CIPHER_D69_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* FOURSQUARE_CIPHER_D69_ERRORS_H */
