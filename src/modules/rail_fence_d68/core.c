#include "interface.h"
#include <math.h>
#include <string.h>

static size_t rail_fence_pos_d68(size_t index, size_t rails) {
    if (rails <= 1U) return 0U;
    size_t cycle = 2U * (rails - 1U);
    size_t m = index % cycle;
    return (m < rails) ? m : cycle - m;
}

rail_fence_d68_err_t rail_fence_d68_init(rail_fence_d68_t* cipher, size_t rails) {
    if (cipher == NULL) return RAIL_FENCE_D68_ERR_NULL;
    if (rails < 1U || rails > RAIL_FENCE_D68_MAX_RAILS) return RAIL_FENCE_D68_ERR_BOUNDS;
    cipher->rails = rails;
    return RAIL_FENCE_D68_OK;
}

rail_fence_d68_err_t rail_fence_d68_encrypt(const rail_fence_d68_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return RAIL_FENCE_D68_ERR_NULL;
    if (in == NULL && len != 0U) return RAIL_FENCE_D68_ERR_NULL;
    if (len > RAIL_FENCE_D68_MAX_TEXT) return RAIL_FENCE_D68_ERR_BOUNDS;
    size_t rails = cipher->rails;
    if (rails < 1U || rails > RAIL_FENCE_D68_MAX_RAILS) return RAIL_FENCE_D68_ERR_INVALID;
    size_t k = 0U;
    for (size_t r = 0U; r < rails; ++r) {
        for (size_t i = 0U; i < len; ++i) {
            if (rail_fence_pos_d68(i, rails) == r) out[k++] = in[i];
        }
    }
    return (k == len) ? RAIL_FENCE_D68_OK : RAIL_FENCE_D68_ERR_INVARIANT;
}

rail_fence_d68_err_t rail_fence_d68_decrypt(const rail_fence_d68_t* cipher, const char* in, size_t len, char* out) {
    if (cipher == NULL || out == NULL) return RAIL_FENCE_D68_ERR_NULL;
    if (in == NULL && len != 0U) return RAIL_FENCE_D68_ERR_NULL;
    if (len > RAIL_FENCE_D68_MAX_TEXT) return RAIL_FENCE_D68_ERR_BOUNDS;
    size_t rails = cipher->rails;
    if (rails < 1U || rails > RAIL_FENCE_D68_MAX_RAILS) return RAIL_FENCE_D68_ERR_INVALID;
    size_t k = 0U;
    for (size_t r = 0U; r < rails; ++r) {
        for (size_t i = 0U; i < len; ++i) {
            if (rail_fence_pos_d68(i, rails) == r) out[i] = in[k++];
        }
    }
    return (k == len) ? RAIL_FENCE_D68_OK : RAIL_FENCE_D68_ERR_INVARIANT;
}
