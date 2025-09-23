#include <NTL/ZZ.h>
#include <NTL/ZZX.h>
#include <iostream>
#include <gmp.h>
#include <vector>

using namespace std;
using namespace NTL;

ZZX cyclotomic_poly(long n) {
    if (n == 1) {
        ZZX phi;
        SetX(phi); // phi(x) = x
        SetCoeff(phi, 0, -1); // phi(x) = x - 1
        return phi;
    }

    // start with x^n - 1
    ZZX num;
    SetCoeff(num, n, 1);
    SetCoeff(num, 0, -1);

    // divide by all smaller cyclotomic polynomials
    for (long d = 1; d < n; d++) {
        if (n % d == 0) {
            num /= cyclotomic_poly(d);
        }
    }
    return num;
}

int main() {
    ZZX phi5 = cyclotomic_poly(5);
    cout << "Phi_5(x) = " << phi5 << endl;

    ZZX phi8 = cyclotomic_poly(8);
    cout << "Phi_8(x) = " << phi8 << endl;

    return 0;
}
