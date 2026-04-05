#include "Decimal.h"
#include <algorithm>

Decimal::Decimal(int size, unsigned char value) : Array(size, value) {}

Decimal::Decimal(const string& number)
{
    size = number.length();

    for (int i = 0; i < size; i++)
        data[i] = number[size - 1 - i] - '0';
}

Array* Decimal::add(const Array& other) const
{
    const Decimal& o = dynamic_cast<const Decimal&>(other);
    return new Decimal((*this) + o);
}

Decimal Decimal::operator+(const Decimal& o) const
{
    Decimal result(max(size, o.size) + 1, 0);

    int carry = 0;

    for (int i = 0; i < result.size; i++)
    {
        int sum = carry;

        if (i < size) sum += data[i];
        if (i < o.size) sum += o.data[i];

        result.data[i] = sum % 10;
        carry = sum / 10;
    }

    return result;
}

Decimal Decimal::operator-(const Decimal& o) const
{
    Decimal result(size, 0);
    int borrow = 0;

    for (int i = 0; i < size; i++)
    {
        int diff = data[i] - borrow - (i < o.size ? o.data[i] : 0);

        if (diff < 0)
        {
            diff += 10;
            borrow = 1;
        }
        else borrow = 0;

        result.data[i] = diff;
    }

    return result;
}

Decimal Decimal::operator*(const Decimal& o) const
{
    Decimal result(size + o.size, 0);

    for (int i = 0; i < size; i++)
    {
        int carry = 0;

        for (int j = 0; j < o.size; j++)
        {
            int temp = result.data[i + j] + data[i] * o.data[j] + carry;

            result.data[i + j] = temp % 10;
            carry = temp / 10;
        }

        result.data[i + o.size] += carry;
    }

    return result;
}

Decimal Decimal::operator/(const Decimal& o) const
{
    Decimal zero("0");
    if (o == zero) throw runtime_error("Division by zero");

    Decimal temp = *this;
    Decimal result("0");
    Decimal one("1");

    while (temp >= o)
    {
        temp = temp - o;
        result = result + one;
    }

    return result;
}

bool Decimal::operator==(const Decimal& o) const
{
    if (size != o.size) return false;
    for (int i = 0; i < size; i++)
        if (data[i] != o.data[i]) return false;
    return true;
}

bool Decimal::operator!=(const Decimal& o) const { return !(*this == o); }

bool Decimal::operator<(const Decimal& o) const
{
    if (size != o.size) return size < o.size;

    for (int i = size - 1; i >= 0; i--)
        if (data[i] != o.data[i])
            return data[i] < o.data[i];

    return false;
}

bool Decimal::operator>(const Decimal& o) const { return o < *this; }
bool Decimal::operator<=(const Decimal& o) const { return !(*this > o); }
bool Decimal::operator>=(const Decimal& o) const { return !(*this < o); }

const char* Decimal::getType() const { return "Decimal"; }