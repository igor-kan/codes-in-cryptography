#include "interface.h"
#include <assert.h>
#include <math.h>
#include <string.h>

int main(void) {
    assert(diffie_hellman_d1224_validate_len(1) == DIFFIE_HELLMAN_D1224_OK);
    dh_pair_t alice = dh_keygen_d1224(123456789ULL);
    dh_pair_t bob   = dh_keygen_d1224(987654321ULL);
    assert(dh_shared_d1224(bob.pub, alice.priv) == dh_shared_d1224(alice.pub, bob.priv));
    assert(diffie_hellman_d1224_verify_guard(true) == DIFFIE_HELLMAN_D1224_OK);
    return 0;
}
