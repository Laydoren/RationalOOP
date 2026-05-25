#include <iostream>
#include "Rational.h"

using namespace std;

int main() {
    try {
        Rational a(1), b(-3532,13923), c(209,13923);
        cout << "(" << a << ")x^2 + (" << b << ")x + (" << c << ") = 0" << endl;

        Rational D = b * b - Rational(4) * a * c;
        cout << "D = " << D << endl;

        if (D < Rational(0)) {
            cout << "No answer (D < 0)" << endl;
        }
        else {
            Rational sqrtD = rsqrt(D);
            cout << sqrtD << endl;
            Rational x1 = (-b + sqrtD) / (Rational(2) * a);
            Rational x2 = (-b - sqrtD) / (Rational(2) * a);
            cout << "x1 = " << x1 << " (" << (double)x1 << ")" << endl;
            cout << "x2 = " << x2 << " (" << (double)x2 << ")" << endl;
        }
    }
    catch (const overflow_error& e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
