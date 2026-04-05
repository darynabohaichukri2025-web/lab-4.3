#include "Decimal.h"
#include "BitString.h"
#include <iostream>
#include <typeinfo>

using namespace std;

int main()
{
    try
    {
        string s1, s2;
        cout << "Enter first decimal: ";
        cin >> s1;

        cout << "Enter second decimal: ";
        cin >> s2;

        Decimal d1(s1);
        Decimal d2(s2);

        cout << "\n--- Decimal operations ---\n";

        Decimal sum = d1 + d2;
        cout << "Sum: ";
        sum.print();

        Decimal diff = d1 - d2;
        cout << "Difference: ";
        diff.print();

        Decimal mul = d1 * d2;
        cout << "Multiplication: ";
        mul.print();

        Decimal div = d1 / d2;
        cout << "Division: ";
        div.print();

        cout << "\n--- Comparison ---\n";
        cout << "d1 == d2: " << (d1 == d2) << endl;
        cout << "d1 != d2: " << (d1 != d2) << endl;
        cout << "d1 < d2: " << (d1 < d2) << endl;
        cout << "d1 > d2: " << (d1 > d2) << endl;
        cout << "d1 <= d2: " << (d1 <= d2) << endl;
        cout << "d1 >= d2: " << (d1 >= d2) << endl;

        BitString b1(4, 1); // 1111
        BitString b2(4, 0); // 0000

        cout << "\n--- BitString operations ---\n";

        (b1 & b2).print();
        (b1 | b2).print();
        (b1 ^ b2).print();
        (~b1).print();

        cout << "Shift left: ";
        b1.shiftLeft(1).print();

        cout << "Shift right: ";
        b1.shiftRight(1).print();

        cout << "\n--- Polymorphism ---\n";

        Array* arr;

        arr = &d1;
        cout << "Type: " << arr->getType() << endl;
        cout << "RTTI: " << typeid(*arr).name() << endl;

        arr = &b1;
        cout << "Type: " << arr->getType() << endl;
        cout << "RTTI: " << typeid(*arr).name() << endl;


        cout << "\n--- Virtual calls ---\n";

        Array* r1 = d1.add(d2);
        r1->print();

        Array* ptr = &d1;
        Array* r2 = ptr->add(d2);
        r2->print();

        Array& ref = d1;
        Array* r3 = ref.add(d2);
        r3->print();

        delete r1;
        delete r2;
        delete r3;
    }
    catch (exception& e)
    {
        cout << "Error: " << e.what() << endl;
    }

    return 0;
}