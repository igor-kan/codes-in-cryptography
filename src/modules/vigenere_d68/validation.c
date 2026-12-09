#include "interface.h"

vigenere_d68_err_t vigenere_d68_validate_len(size_t n) {
    if (n == 0) {
        return VIGENERE_D68_ERR_INVALID;
    }
    return VIGENERE_D68_OK;
}
