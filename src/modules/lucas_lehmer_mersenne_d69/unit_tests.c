#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(lucas_lehmer_mersenne_d69_validate_len(1) == LUCAS_LEHMER_MERSENNE_D69_OK);
    lucas_lehmer_mersenne_d69_t ctx;
    bool pr = false;
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 2U) == LUCAS_LEHMER_MERSENNE_D69_OK);
    assert(lucas_lehmer_mersenne_d69_value(&ctx) == 3ULL);
    assert(lucas_lehmer_mersenne_d69_test(&ctx, &pr) == LUCAS_LEHMER_MERSENNE_D69_OK && pr);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 11U) == LUCAS_LEHMER_MERSENNE_D69_OK);
    assert(lucas_lehmer_mersenne_d69_value(&ctx) == 2047ULL);
    assert(lucas_lehmer_mersenne_d69_test(&ctx, &pr) == LUCAS_LEHMER_MERSENNE_D69_OK && !pr);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 13U) == LUCAS_LEHMER_MERSENNE_D69_OK);
    assert(lucas_lehmer_mersenne_d69_value(&ctx) == 8191ULL);
    assert(lucas_lehmer_mersenne_d69_test(&ctx, &pr) == LUCAS_LEHMER_MERSENNE_D69_OK && pr);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 19U) == LUCAS_LEHMER_MERSENNE_D69_OK);
    assert(lucas_lehmer_mersenne_d69_value(&ctx) == 524287ULL);
    assert(lucas_lehmer_mersenne_d69_test(&ctx, &pr) == LUCAS_LEHMER_MERSENNE_D69_OK && pr);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 31U) == LUCAS_LEHMER_MERSENNE_D69_OK);
    assert(lucas_lehmer_mersenne_d69_value(&ctx) == 2147483647ULL);
    assert(lucas_lehmer_mersenne_d69_test(&ctx, &pr) == LUCAS_LEHMER_MERSENNE_D69_OK && pr);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 61U) == LUCAS_LEHMER_MERSENNE_D69_OK);
    assert(lucas_lehmer_mersenne_d69_value(&ctx) == 2305843009213693951ULL);
    assert(lucas_lehmer_mersenne_d69_test(&ctx, &pr) == LUCAS_LEHMER_MERSENNE_D69_OK && pr);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 9U) == LUCAS_LEHMER_MERSENNE_D69_ERR_INVALID);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 1U) == LUCAS_LEHMER_MERSENNE_D69_ERR_BOUNDS);
    assert(lucas_lehmer_mersenne_d69_init(&ctx, 64U) == LUCAS_LEHMER_MERSENNE_D69_ERR_BOUNDS);
    assert(lucas_lehmer_mersenne_d69_verify_guard(true) == LUCAS_LEHMER_MERSENNE_D69_OK);
    return 0;
}
