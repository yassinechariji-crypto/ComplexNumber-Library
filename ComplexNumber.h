#pragma once
#include <iostream>
#include <stdexcept>
#include <string>

// Custom exception for division by zero
class ComplexDivideByZero : public std::runtime_error {
public:
    ComplexDivideByZero(const std::string& message) : std::runtime_error(message) {}
    virtual ~ComplexDivideByZero() override final {}
};

class ComplexNumber {
private:
    double real;
    double imaginary;

public:
    // Constructor
    ComplexNumber(double real = 0.0, double imaginary = 0.0);

    // Destructor
    ~ComplexNumber();

    // Stream operators
    friend std::ostream& operator<<(std::ostream& os, const ComplexNumber& c);
    friend std::istream& operator>>(std::istream& is, ComplexNumber& c);

    // Arithmetic operators
    ComplexNumber operator+(const ComplexNumber& other) const;
    ComplexNumber operator-(const ComplexNumber& other) const;
    ComplexNumber operator*(const ComplexNumber& other) const;
    ComplexNumber operator/(const ComplexNumber& other) const;

    // Relational operators
    bool operator==(const ComplexNumber& other) const;
    bool operator!=(const ComplexNumber& other) const;

    // Rotation operator
    ComplexNumber operator^(double angle) const;

    // Increment operators
    ComplexNumber  operator++(int);   // postfix
    ComplexNumber& operator++();      // prefix

    // Decrement operators
    ComplexNumber  operator--(int);   // postfix
    ComplexNumber& operator--();      // prefix

    // Index operator
    double operator[](int index) const;

    // Modulus operator
    double operator~() const;

    // Conjugate operator
    ComplexNumber operator!() const;
};