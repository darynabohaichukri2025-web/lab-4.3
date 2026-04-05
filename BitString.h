#pragma once
#include "Array.h"

class BitString : public Array
{
public:
    BitString(int size = 1, unsigned char value = 0);

    Array* add(const Array& other) const override;

    BitString operator&(const BitString& other) const;
    BitString operator|(const BitString& other) const;
    BitString operator^(const BitString& other) const;
    BitString operator~() const;

    BitString shiftLeft(int n) const;
    BitString shiftRight(int n) const;

    const char* getType() const override;
};