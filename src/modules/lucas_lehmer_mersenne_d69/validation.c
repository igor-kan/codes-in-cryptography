#include "interface.h"

lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_validate_len(size_t n) {
    if (n == 0) {
        return LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID;
    }
    return LUCAS_LEHMER_MERSENNE_D69_OK;
}
