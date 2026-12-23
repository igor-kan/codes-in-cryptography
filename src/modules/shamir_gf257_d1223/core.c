#include "interface.h"
#include <math.h>
#include <string.h>

static int mod_inv(int a) {
    a %= SSS_P; if (a < 0) a += SSS_P;
    int res = 1, b = a, e = SSS_P - 2;
    while (e > 0) {
        if (e & 1) res = (res * b) % SSS_P;
        b = (b * b) % SSS_P; e >>= 1;
    }
    return res;
}
int sss_eval_d1223(const int* coeffs, int t, int x) {
    int y = 0, xp = 1;
    for (int i = 0; i < t; ++i) {
        y = (y + coeffs[i] * xp) % SSS_P;
        xp = (xp * x) % SSS_P;
    }
    return (y + SSS_P) % SSS_P;
}
int sss_recover_d1223(const sss_share_t* shares, int t) {
    int secret = 0;
    for (int i = 0; i < t; ++i) {
        int num = 1, den = 1;
        for (int j = 0; j < t; ++j) {
            if (i == j) continue;
            num = (num * ((SSS_P - shares[j].x) % SSS_P)) % SSS_P;
            int d = (shares[i].x - shares[j].x) % SSS_P;
            if (d < 0) d += SSS_P;
            den = (den * d) % SSS_P;
        }
        int li = (num * mod_inv(den)) % SSS_P;
        secret = (secret + shares[i].y * li) % SSS_P;
    }
    return (secret + SSS_P) % SSS_P;
}
