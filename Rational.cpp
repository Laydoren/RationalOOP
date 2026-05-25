#include "Rational.h"
#include <cstdlib>
#include <iostream>
#include <climits>
#include <cmath>


Rational::Rational()
{
    numer = 0;
    denom = 1;
}

Rational::Rational(int number)
{
    numer = (long long)number;
    denom = 1;
}

Rational::Rational(int n, int d)
{
    if (d == 0)
        throw invalid_argument("Denominator cannot be zero");
    numer = (long long)n;
    denom = (long long)d;
    simplify();
}

Rational::Rational(double d)
{
    if (d == 0.0) { numer = 0; denom = 1; return; }

    unsigned long long bits = *(unsigned long long*) & d;

    unsigned long long sign = (bits >> 63) & 0x1;
    unsigned long long exponent_bits = (bits >> 52) & 0x7FF;
    unsigned long long mantissa = bits & 0xFFFFFFFFFFFFF;

    long long m = (long long)((1ULL << 52) | mantissa);
    int shift = (int)exponent_bits - 1023 - 52;

    numer = sign ? -m : m;
    denom = 1;

    if (shift >= 0)
    {
        numer <<= shift;
    }
    else
        denom <<= -shift;

    simplify();
}

void Rational::simplify()
{
    if (denom == 0) return;

    if (denom < 0)
    {
        numer = -numer;
        denom = -denom;
    }

    long long a = abs(numer), b = denom;

    while (b != 0)
    {
        long long t = b;
        b = a % b;
        a = t;
    }

    if (a > 1)
    {
        numer /= a;
        denom /= a;
    }
}

Rational& Rational::operator +=(const Rational& r)
{
    if (numer > 0 && r.numer > 0 && r.denom > 0 && denom > 0)
    {
        if (numer > LLONG_MAX / r.denom || r.numer > LLONG_MAX / denom)
            throw overflow_error("Overflow in operator +=");
        if (numer * r.denom > LLONG_MAX - denom * r.numer)
            throw overflow_error("Overflow in operator +=");
    }
    if (denom > LLONG_MAX / r.denom)
        throw overflow_error("Overflow in operator +=");

    numer = (numer * r.denom + denom * r.numer);
    denom *= r.denom;
    simplify();
    return *this;
}

Rational Rational::operator +(const Rational& r) const
{
    Rational res(*this);
    return res += r;
}

Rational Rational::operator -() const
{
    Rational r;
    r.numer = -numer;
    r.denom = denom;
    return r;
}

Rational& Rational::operator -=(const Rational& r)
{
    return (*this += (-r));
}

Rational Rational::operator -(const Rational& r) const
{
    Rational res(*this);
    return res -= r;
}

Rational& Rational::operator *=(const Rational& r)
{
    if (numer != 0 && r.numer != 0 && abs(numer) > LLONG_MAX / abs(r.numer))
        throw overflow_error("Overflow in operator *=");
    if (abs(denom) > LLONG_MAX / abs(r.denom))
        throw overflow_error("Overflow in operator *=");
    numer *= r.numer;
    denom *= r.denom;
    simplify();
    return *this;
}

Rational Rational::operator *(const Rational& r) const
{
    Rational res(*this);
    return res *= r;
}

Rational& Rational::operator /=(const Rational& r)
{
    if (r.numer == 0)
        throw invalid_argument("Division by zero");
    numer *= r.denom;
    denom *= r.numer;
    simplify();
    return *this;
}

Rational Rational::operator /(const Rational& r) const
{
    Rational res(*this);
    return res /= r;
}

Rational& Rational::operator ++()
{
    if (denom > LLONG_MAX - abs(numer))
        throw overflow_error("Overflow in operator ++");
    numer += denom;
    return *this;
}

Rational Rational::operator ++(int)
{
    Rational r(*this);
    if (denom > LLONG_MAX - abs(numer))
        throw overflow_error("Overflow in operator ++");
    numer += denom;
    return r;
}

bool Rational::operator ==(const Rational& r) const
{
    return (numer == r.numer) && (denom == r.denom);
}

bool Rational::operator !=(const Rational& r) const
{
    return !(*this == r);
}

bool Rational::operator <(const Rational& r) const
{
    if (numer > LLONG_MAX / r.denom || r.numer > LLONG_MAX / denom)
        throw overflow_error("Overflow in operator <");
    return numer * r.denom < r.numer * denom;
}

bool Rational::operator >(const Rational& r) const
{
    if (numer > LLONG_MAX / r.denom || r.numer > LLONG_MAX / denom)
        throw overflow_error("Overflow in operator >");
    return numer * r.denom > r.numer * denom;
}

Rational::operator int() const
{
    return numer / denom;
}

Rational::operator double() const
{
    return (double)numer / denom;
}

istream& operator >>(istream& in, Rational& r)
{
    in >> r.numer >> r.denom;
    if (r.denom == 0)
        throw invalid_argument("Denominator cannot be zero");
    r.simplify();
    return in;
}

ostream& operator <<(ostream& out, const Rational& r)
{
    out << r.numer << "/" << r.denom;
    return out;
}

Rational rsqrt(const Rational& r)
{
    if (r.numer < 0)
        throw invalid_argument("Square root of negative number");
    int a = r.numer;
    int b = r.denom;
    for (int i = 0; i < 25; i++)
    {
        if (a == 0 || b == 0)
            throw invalid_argument("Zero in rsqrt iteration");
        if (r.numer / a < 0 || r.denom / b < 0)
            throw invalid_argument("Negative result in rsqrt iteration");
        a = (a + r.numer / a) / 2;
        b = (b + r.denom / b) / 2;
        if (a < 0 || b < 0)
            throw invalid_argument("Negative value in rsqrt iteration");
    }
    return Rational(a, b);
}
