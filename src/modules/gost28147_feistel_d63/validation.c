#include "interface.h"

gost28147_feistel_d63_err_t gost28147_feistel_d63_validate_len(size_t n) {
    if (n == 0) {
        return GOST28147_FEISTEL_D63_ERR_INVALID;
    }
    return GOST28147_FEISTEL_D63_OK;
}
