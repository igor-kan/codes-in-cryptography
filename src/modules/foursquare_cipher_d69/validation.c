#include "interface.h"

foursquare_cipher_d69_err_t foursquare_cipher_d69_validate_len(size_t n) {
    if (n == 0) {
        return FOURSQUARE_CIPHER_D69_ERR_INVALID;
    }
    return FOURSQUARE_CIPHER_D69_OK;
}
