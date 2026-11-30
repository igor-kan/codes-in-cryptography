#include "interface.h"

gost28147_feistel_d63_err_t gost28147_feistel_d63_verify_guard(bool cond) {
    if (!cond) {
        return GOST28147_FEISTEL_D63_ERR_INVARIANT;
    }
    return GOST28147_FEISTEL_D63_OK;
}
