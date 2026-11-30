#include "interface.h"

playfair_digraph_d63_err_t playfair_digraph_d63_verify_guard(bool cond) {
    if (!cond) {
        return PLAYFAIR_DIGRAPH_D63_ERR_INVARIANT;
    }
    return PLAYFAIR_DIGRAPH_D63_OK;
}
