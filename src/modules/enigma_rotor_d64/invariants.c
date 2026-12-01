#include "interface.h"

enigma_rotor_d64_err_t enigma_rotor_d64_verify_guard(bool cond) {
    if (!cond) {
        return ENIGMA_ROTOR_D64_ERR_INVARIANT;
    }
    return ENIGMA_ROTOR_D64_OK;
}
