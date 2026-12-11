#include "interface.h"

lucas_lehmer_mersenne_d69_err_t lucas_lehmer_mersenne_d69_verify_guard(bool cond) {
    if (!cond) {
        return LUCAS_LEHMER_MERSENNE_D69_ERR_INVARIANT;
    }
    return LUCAS_LEHMER_MERSENNE_D69_OK;
}
