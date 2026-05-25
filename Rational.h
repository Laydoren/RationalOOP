#pragma once
#include <iostream>
#include <stdexcept>

using namespace std;

class Rational
{
private:
    void simplify();

public:
    long long numer;
    long long denom;

    Rational();
    Rational(int number);
    Rational(int n, int d);
    Rational(double d);

    Rational& operator +=(const Rational& r);
    Rational operator +(const Rational& r) const;
    Rational operator -() const;
    Rational& operator -=(const Rational& r);
    Rational operator -(const Rational& r) const;

    Rational& operator *=(const Rational& r);
    Rational operator *(const Rational& r) const;
    Rational& operator /=(const Rational& r);
    Rational operator /(const Rational& r) const;

    Rational& operator ++();
    Rational operator ++(int);

    bool operator ==(const Rational& r) const;
    bool operator !=(const Rational& r) const;
    bool operator <(const Rational& r) const;
    bool operator >(const Rational& r) const;

    operator int() const;
    operator double() const;

    friend istream& operator >>(istream& in, Rational& r);
    friend ostream& operator <<(ostream& out, const Rational& r);
};

Rational rsqrt(const Rational& r);
