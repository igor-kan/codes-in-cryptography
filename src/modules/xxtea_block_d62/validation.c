#include "interface.h"

xxtea_block_d62_err_t xxtea_block_d62_validate_len(size_t n) {
    if (n == 0) {
        return XXTEA_BLOCK_D62_ERR_INVALID;
    }
    return XXTEA_BLOCK_D62_OK;
}
