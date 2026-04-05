#include "Array.h"

Array::Array(int size, unsigned char value)
{
    if (size < 0 || size > MAX_SIZE)
        throw invalid_argument("Invalid size");

    this->size = size;

    for (int i = 0; i < size; i++)
        data[i] = value;
}

int Array::getSize() const { return size; }

void Array::rangeCheck(int index) const
{
    if (index < 0 || index >= size)
        throw out_of_range("Index out of range");
}

unsigned char& Array::operator[](int index)
{
    rangeCheck(index);
    return data[index];
}

const unsigned char& Array::operator[](int index) const
{
    rangeCheck(index);
    return data[index];
}

Array* Array::add(const Array& other) const
{
    int maxSize = max(size, other.size);
    Array* result = new Array(maxSize, 0);

    for (int i = 0; i < maxSize; i++)
    {
        unsigned char a = (i < size) ? data[i] : 0;
        unsigned char b = (i < other.size) ? other.data[i] : 0;

        result->data[i] = a + b;
    }

    return result;
}

void Array::print() const
{
    for (int i = size - 1; i >= 0; i--)
        cout << (int)data[i];
    cout << endl;
}

const char* Array::getType() const { return "Array"; }