#include "interface.h"

cmac_aes128_d62_err_t cmac_aes128_d62_verify_guard(bool cond) {
    if (!cond) {
        return CMAC_AES128_D62_ERR_INVARIANT;
    }
    return CMAC_AES128_D62_OK;
}
