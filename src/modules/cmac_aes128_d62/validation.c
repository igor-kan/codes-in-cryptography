#include "interface.h"

cmac_aes128_d62_err_t cmac_aes128_d62_validate_len(size_t n) {
    if (n == 0) {
        return CMAC_AES128_D62_ERR_INVALID;
    }
    return CMAC_AES128_D62_OK;
}
