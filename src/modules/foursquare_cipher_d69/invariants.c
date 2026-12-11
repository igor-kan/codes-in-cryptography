#include "interface.h"

foursquare_cipher_d69_err_t foursquare_cipher_d69_verify_guard(bool cond) {
    if (!cond) {
        return FOURSQUARE_CIPHER_D69_ERR_INVARIANT;
    }
    return FOURSQUARE_CIPHER_D69_OK;
}
