#include "interface.h"

enigma_rotor_d64_err_t enigma_rotor_d64_validate_len(size_t n) {
    if (n == 0) {
        return ENIGMA_ROTOR_D64_ERR_INVALID;
    }
    return ENIGMA_ROTOR_D64_OK;
}
