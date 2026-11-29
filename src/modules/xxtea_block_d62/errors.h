#ifndef XXTEA_BLOCK_D62_ERRORS_H
#define XXTEA_BLOCK_D62_ERRORS_H

typedef enum xxtea_block_d62_err {
    XXTEA_BLOCK_D62_OK = 0,
    XXTEA_BLOCK_D62_ERR_NULL = -1,
    XXTEA_BLOCK_D62_ERR_BOUNDS = -2,
    XXTEA_BLOCK_D62_ERR_INVALID = -3,
    XXTEA_BLOCK_D62_ERR_OVERFLOW = -4,
    XXTEA_BLOCK_D62_ERR_INVARIANT = -5
} xxtea_block_d62_err_t;



static inline const char* xxtea_block_d62_err_str(xxtea_block_d62_err_t err) {
    switch (err) {
        case XXTEA_BLOCK_D62_OK: return "ok";
        case XXTEA_BLOCK_D62_ERR_NULL: return "null pointer supplied";
        case XXTEA_BLOCK_D62_ERR_BOUNDS: return "dimension or capacity out of bounds";
        case XXTEA_BLOCK_D62_ERR_INVALID: return "domain precondition violated";
        case XXTEA_BLOCK_D62_ERR_OVERFLOW: return "arithmetic overflow or non-finite value";
        case XXTEA_BLOCK_D62_ERR_INVARIANT: return "postcondition invariant violated";
        default: return "unknown error";
    }
}

#endif /* XXTEA_BLOCK_D62_ERRORS_H */
