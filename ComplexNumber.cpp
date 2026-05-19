#include "ComplexNumber.h"
#include <stdexcept>
#include <cmath>
using namespace std;

ComplexNumber::ComplexNumber(double real, double imaginary) : real(real), imaginary(imaginary) 
{}

ComplexNumber::~ComplexNumber() {}

// << Output: prints in format "a + bi" or "a - bi"
ostream& operator<<(ostream& os, const ComplexNumber& c) {
    os << c.real;
    if (c.imaginary >= 0)
        os << " + " << c.imaginary << "i";
    else
        os << " - " << abs(c.imaginary) << "i";
    return os;
}

// >> Input: expects format "a b" (real and imaginary separated by space)
istream& operator>>(istream& is, ComplexNumber& c) {
    is >> c.real >> c.imaginary;
    return is;
}

// + Addition: (a+bi) + (c+di) = (a+c) + (b+d)i
ComplexNumber ComplexNumber::operator+(const ComplexNumber& other) const {
    return ComplexNumber(real + other.real, imaginary + other.imaginary);
}

// - Subtraction: (a+bi) - (c+di) = (a-c) + (b-d)i
ComplexNumber ComplexNumber::operator-(const ComplexNumber& other) const {
    return ComplexNumber(real - other.real, imaginary - other.imaginary);
}

// * Multiplication: (a+bi)(c+di) = (ac-bd) + (ad+bc)i
ComplexNumber ComplexNumber::operator*(const ComplexNumber& other) const {
    return ComplexNumber(
        (real * other.real) - (imaginary * other.imaginary),
        (real * other.imaginary) + (imaginary * other.real)
    );
}

// / Division: (a+bi)/(c+di) = [(ac+bd) + (bc-ad)i] / (c^2+d^2)
// Throws ComplexDivideByZero if divisor magnitude is zero
ComplexNumber ComplexNumber::operator/(const ComplexNumber& other) const {
    double magnitude = (other.real * other.real) + (other.imaginary * other.imaginary);
    if (magnitude == 0.0)
        throw ComplexDivideByZero("Cannot divide by a complex number with zero magnitude.");
    return ComplexNumber(
        ((real * other.real) + (imaginary * other.imaginary)) / magnitude,
        ((imaginary * other.real) - (real * other.imaginary)) / magnitude
    );
}

// == Equality: both real and imaginary parts must match
bool ComplexNumber::operator==(const ComplexNumber& other) const {
    return (real == other.real) && (imaginary == other.imaginary);
}

// != Inequality: opposite of ==
bool ComplexNumber::operator!=(const ComplexNumber& other) const {
	return !(*this == other); // make use of previous operator
}

// ^ Rotation by angle X (in radians):
// (a+bi)^X = (a*cosX - b*sinX) + (a*sinX + b*cosX)i
ComplexNumber ComplexNumber::operator^(double angle) const {
    return ComplexNumber(
        (real * cos(angle)) - (imaginary * sin(angle)),
        (real * sin(angle)) + (imaginary * cos(angle))
    );
}

// Postfix ++: return old value, then increment both parts
ComplexNumber ComplexNumber::operator++(int) {
    ComplexNumber old = *this;
    real++;
    imaginary++;
    return old;
}

// Prefix ++: increment both parts, then return
ComplexNumber& ComplexNumber::operator++() {
    real++;
    imaginary++;
    return *this;
}

// Postfix --: return old value, then decrement both parts
ComplexNumber ComplexNumber::operator--(int) {
    ComplexNumber old = *this;
    real--;
    imaginary--;
    return old;
}

// Prefix --: decrement both parts, then return
ComplexNumber& ComplexNumber::operator--() {
    real--;
    imaginary--;
    return *this;
}

// [] Index: 0 = real, 1 = imaginary, anything else throws
double ComplexNumber::operator[](int index) const {
    if (index == 0) return real;
    if (index == 1) return imaginary;
    throw std::out_of_range("Index must be 0 (real) or 1 (imaginary).");
}

// ~ Modulus: sqrt(a^2 + b^2)
double ComplexNumber::operator~() const {
    return sqrt((real * real) + (imaginary * imaginary));
}

// ! Conjugate: a + bi -> a - bi,
ComplexNumber ComplexNumber::operator!() const {
    return ComplexNumber(real, -imaginary);
}