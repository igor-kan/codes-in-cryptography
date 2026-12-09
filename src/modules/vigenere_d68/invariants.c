#include "interface.h"

vigenere_d68_err_t vigenere_d68_verify_guard(bool cond) {
    if (!cond) {
        return VIGENERE_D68_ERR_INVARIANT;
    }
    return VIGENERE_D68_OK;
}
