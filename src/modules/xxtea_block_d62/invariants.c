#include "interface.h"

xxtea_block_d62_err_t xxtea_block_d62_verify_guard(bool cond) {
    if (!cond) {
        return XXTEA_BLOCK_D62_ERR_INVARIANT;
    }
    return XXTEA_BLOCK_D62_OK;
}
