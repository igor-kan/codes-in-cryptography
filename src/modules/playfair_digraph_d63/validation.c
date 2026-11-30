#include "interface.h"

playfair_digraph_d63_err_t playfair_digraph_d63_validate_len(size_t n) {
    if (n == 0) {
        return PLAYFAIR_DIGRAPH_D63_ERR_INVALID;
    }
    return PLAYFAIR_DIGRAPH_D63_OK;
}
