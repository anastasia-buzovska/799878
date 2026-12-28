#include <iostream>
#include "Array.h"

using namespace std;

int main()
{
    try
    {
        Array<int> numbers(5, 5);

        numbers.Add(10);
        numbers.Add(20);
        numbers.Add(30);
        numbers.Add(40);
        numbers.Add(50);
        numbers.Add(60);

        cout << "Array:" << endl;
        numbers.Display();

        cout << "Allocated size: " << numbers.GetSize() << endl;
        cout << "Upper bound: " << numbers.GetUpperBound() << endl;

        numbers.SetAt(1, 25);
        cout << endl << "After SetAt:" << endl;
        numbers.Display();

        numbers.InsertAt(2, 99);
        cout << endl << "After InsertAt:" << endl;
        numbers.Display();

        numbers.RemoveAt(2);
        cout << endl << "After RemoveAt:" << endl;
        numbers.Display();

        cout << endl << "Element at index 0: " << numbers.GetAt(0) << endl;
        cout << "Element using operator[]: " << numbers[1] << endl;

        Array<int> extra(2);
        extra.Add(70);
        extra.Add(80);

        numbers.Append(extra);
        cout << endl << "After Append:" << endl;
        numbers.Display();

        Array<int> copy;
        copy = numbers;

        cout << endl << "Copied array:" << endl;
        copy.Display();

        cout << "Is empty: " << (copy.IsEmpty() ? "Yes" : "No") << endl;

        copy.FreeExtra();
        cout << "Size after FreeExtra: " << copy.GetSize() << endl;

        copy.RemoveAll();
        cout << "Is empty after RemoveAll: "
             << (copy.IsEmpty() ? "Yes" : "No") << endl;
    }
    catch (const exception& error)
    {
        cout << "Error: " << error.what() << endl;
    }

    return 0;
}
