#include "ComplexNumber.h"
#include <iostream>
#include <sstream>
using namespace std;


void testComplexNumber() {
    cout << "------- Task 2.2 -------" << endl << endl;

    ComplexNumber c1(3.0, 4.0);
    ComplexNumber c2(1.0, 2.0);

    // << and >> Stream operators

    cout << "--- Stream Operators ---" << endl;
    cout << "c1: " << c1 << endl;
    cout << "c2: " << c2 << endl;

    ComplexNumber c3;
    istringstream input("5.0 6.0");
    input >> c3;
    cout << "c3 (from stream '5.0 6.0'): " << c3 << endl << endl;

    // Arithmetic operators
    cout << "--- Arithmetic Operators ---" << endl;
    cout << "c1 + c2: " << (c1 + c2) << endl;  // (4, 6)
    cout << "c1 - c2: " << (c1 - c2) << endl;  // (2, 2)
    cout << "c1 * c2: " << (c1 * c2) << endl;  // (3-8) + (6+4)i = (-5, 10)
    cout << "c1 / c2: " << (c1 / c2) << endl;  // ((3+8)/5) + ((4-6)/5)i = (2.2, -0.4)
    cout << endl;

    // Prefix and Postfix ++
    cout << "--- Increment Operators ---" << endl;
    ComplexNumber c4(3.0, 4.0);
    cout << "Original c4:          " << c4 << endl;  // (3, 4)
    cout << "After ++c4 (prefix):  " << ++c4 << endl;  // (4, 5)
    cout << "c4 after prefix ++:   " << c4 << endl;  // (4, 5)
    cout << "After c4++ (postfix): " << c4++ << endl;  // (4, 5) old value returned
    cout << "c4 after postfix ++:  " << c4 << endl;  // (5, 6)
    cout << endl;

    // Prefix and Postfix --
    cout << "--- Decrement Operators ---" << endl;
    ComplexNumber c5(3.0, 4.0);
    cout << "Original c5:          " << c5 << endl;  // (3, 4)
    cout << "After --c5 (prefix):  " << --c5 << endl;  // (2, 3)
    cout << "c5 after prefix --:   " << c5 << endl;  // (2, 3)
    cout << "After c5-- (postfix): " << c5-- << endl;  // (2, 3) old value returned
    cout << "c5 after postfix --:  " << c5 << endl;  // (1, 2)
    cout << endl;

    // Relational operators
    cout << "--- Relational Operators ---" << endl;
    ComplexNumber c6(3.0, 4.0);
    ComplexNumber c7(3.0, 4.0);
    ComplexNumber c8(1.0, 2.0);
    cout << "c6: " << c6 << " | c7: " << c7 << " | c8: " << c8 << endl;
    cout << "c6 == c7 (expect 1): " << (c6 == c7) << endl;  // true
    cout << "c6 == c8 (expect 0): " << (c6 == c8) << endl;  // false
    cout << "c6 != c8 (expect 1): " << (c6 != c8) << endl;  // true
    cout << "c6 != c7 (expect 0): " << (c6 != c7) << endl;  // false
    cout << endl;

    // Rotation operator ^
    double pi = 3.14159265358979323846;
    cout << "--- Rotation Operator ---" << endl;
    ComplexNumber c9(1.0, 0.0);
    cout << "c9 original: " << c9 << endl;                          // (1, 0)
    cout << "c9 ^ 90deg (expect 0 + 1i): " << (c9 ^ (pi / 2)) << endl;          // (0, 1)
    cout << "c9 ^ 180deg (expect -1 + 0i): " << (c9 ^ pi) << endl;                 // (-1, 0)
    cout << "c9 ^ 360deg (expect 1 + 0i): " << (c9 ^ (2 * pi)) << endl;           // (1, 0)
    cout << endl;

    // Index operator []
    cout << "--- Index Operator ---" << endl;
    ComplexNumber c10(3.0, 4.0);
    cout << "c10:               " << c10 << endl;
    cout << "c10[0] real:       " << c10[0] << endl;  // 3.0
    cout << "c10[1] imaginary:  " << c10[1] << endl;  // 4.0

    // Handling out-of-range access
	cout << "Attempting out-of-range index access (c10[2]):" << endl;
    try {
        cout << "Invalid index access (c1[2]): " << c1[2] << endl;
    }
    catch (const std::out_of_range& e) {
        cout << "Error: " << e.what() << endl;
    }

    // Modulus operator ~
    cout << "--- Modulus Operator ---" << endl;
    ComplexNumber c11(3.0, 4.0);
    cout << "c11:               " << c11 << endl;
    cout << "~c11 (expect 5):   " << ~c11 << endl;  // sqrt(9+16) = 5
    cout << endl;

    // Conjugate operator !
    cout << "--- Conjugate Operator ---" << endl;
    ComplexNumber c12(3.0, 4.0);
    cout << "c12:               " << c12 << endl;  // 3 + 4i
    cout << "!c12 (expect 3-4i):" << !c12 << endl;  // 3 - 4i
    cout << endl;

    // Handling division by zero
	cout << "--- Attempting division by zero ---" << endl;
    try {
        ComplexNumber zero(0.0, 0.0);
        ComplexNumber result = c1 / zero;
        cout << "FAIL: No exception thrown." << endl;
    }
    catch (const ComplexDivideByZero& e) {
        cout << "Division by Zero: " << e.what() << endl;
    }
    cout << endl;

    cout << "------- End Task 2.2 -------" << endl;
}

void testMandelbrotSet() {
    cout << "------- Task 2.3 -------" << endl << endl;

    // Initial values
    ComplexNumber z(0.0, 0.0);       // starting z
    ComplexNumber c(-0.75, 0.1);     // chosen c value
    int n = 100;                     // number of iterations
    double escapeRadius = 2.0;       // if |z| exceeds this, it has escaped

    cout << "Initial Z:        " << z << endl;
    cout << "C:                " << c << endl;
    cout << "Max iterations:   " << n << endl;
    cout << "Escape radius:    " << escapeRadius << endl << endl;

    int escapedAt = -1;  // -1 means never escaped

    for (int i = 0; i < n; i++) {
        z = (z * z) + c;  // z(n+1) = z(n)^2 + c

        cout << "Iteration " << i + 1 << ": z = " << z
            << " | |z| = " << ~z << endl;

        if (~z > escapeRadius) {  // ~z is our modulus operator
            escapedAt = i + 1;
            break;
        }
    }

    cout << endl;

    if (escapedAt == -1)
        cout << "Result: c = " << c << " is IN the Mandelbrot set (did not escape after " << n << " iterations)" << endl;
    else
        cout << "Result: c = " << c << " is NOT in the Mandelbrot set (escaped at iteration " << escapedAt << ")" << endl;

    cout << endl;

    // Test a point we know escapes (outside the set)
    cout << "--- Testing a point outside the set ---" << endl;
    ComplexNumber z2(0.0, 0.0);
    ComplexNumber c2(2.0, 2.0);  // this will escape very quickly
    int escapedAt2 = -1;

    cout << "C: " << c2 << endl;
    for (int i = 0; i < n; i++) {
        z2 = (z2 * z2) + c2;
        cout << "Iteration " << i + 1 << ": z = " << z2
            << " | |z| = " << ~z2 << endl;
        if (~z2 > escapeRadius) {
            escapedAt2 = i + 1;
            break;
        }
    }

    cout << endl;
    if (escapedAt2 == -1)
        cout << "Result: c = " << c2 << " is IN the Mandelbrot set" << endl;
    else
        cout << "Result: c = " << c2 << " is NOT in the Mandelbrot set (escaped at iteration " << escapedAt2 << ")" << endl;

    cout << endl;

    // Test a point we know is inside (origin)
    cout << "--- Testing a point inside the set ---" << endl;
    ComplexNumber z3(0.0, 0.0);
    ComplexNumber c3(0.0, 0.0);  // z stays 0 forever
    int escapedAt3 = -1;

    cout << "C: " << c3 << endl;
    for (int i = 0; i < n; i++) {
        z3 = (z3 * z3) + c3;
        if (~z3 > escapeRadius) {
            escapedAt3 = i + 1;
            break;
        }
    }

    if (escapedAt3 == -1)
        cout << "Result: c = " << c3 << " is IN the Mandelbrot set (as expected)" << endl;
    else
        cout << "Result: c = " << c3 << " is NOT in the Mandelbrot set (escaped at iteration " << escapedAt3 << ")" << endl;

    cout << endl;
}

int main() {
	testComplexNumber();
    testMandelbrotSet();

	return 0;
}