#pragma once
#include "Array.h"
#include <string>

class Decimal : public Array
{
public:
    Decimal(int size = 1, unsigned char value = 0);
    Decimal(const string& number);

    Array* add(const Array& other) const override;

    Decimal operator+(const Decimal& other) const;
    Decimal operator-(const Decimal& other) const;
    Decimal operator*(const Decimal& other) const;
    Decimal operator/(const Decimal& other) const;

    bool operator==(const Decimal& other) const;
    bool operator!=(const Decimal& other) const;
    bool operator<(const Decimal& other) const;
    bool operator>(const Decimal& other) const;
    bool operator<=(const Decimal& other) const;
    bool operator>=(const Decimal& other) const;

    const char* getType() const override;
};