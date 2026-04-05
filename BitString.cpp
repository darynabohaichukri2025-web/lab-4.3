#include "BitString.h"

BitString::BitString(int size, unsigned char value) : Array(size, value)
{
    for (int i = 0; i < size; i++)
        if (data[i] != 0 && data[i] != 1)
            throw invalid_argument("Only 0 or 1 allowed");
}

Array* BitString::add(const Array& other) const
{
    const BitString& o = dynamic_cast<const BitString&>(other);
    return new BitString((*this) ^ o);
}

BitString BitString::operator&(const BitString& o) const
{
    BitString res(size, 0);
    for (int i = 0; i < size; i++)
        res.data[i] = data[i] & o.data[i];
    return res;
}

BitString BitString::operator|(const BitString& o) const
{
    BitString res(size, 0);
    for (int i = 0; i < size; i++)
        res.data[i] = data[i] | o.data[i];
    return res;
}

BitString BitString::operator^(const BitString& o) const
{
    BitString res(size, 0);
    for (int i = 0; i < size; i++)
        res.data[i] = data[i] ^ o.data[i];
    return res;
}

BitString BitString::operator~() const
{
    BitString res(size, 0);
    for (int i = 0; i < size; i++)
        res.data[i] = !data[i];
    return res;
}

BitString BitString::shiftLeft(int n) const
{
    if (n < 0 || n > size) throw invalid_argument("Invalid shift");

    BitString res(size, 0);
    for (int i = size - 1; i >= n; i--)
        res.data[i] = data[i - n];

    return res;
}

BitString BitString::shiftRight(int n) const
{
    if (n < 0 || n > size) throw invalid_argument("Invalid shift");

    BitString res(size, 0);
    for (int i = 0; i < size - n; i++)
        res.data[i] = data[i + n];

    return res;
}

const char* BitString::getType() const { return "BitString"; }