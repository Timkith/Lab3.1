#include "DynamicArray.h"
#include "SmartPtr.hpp"
#include <iostream>

int main() {
    DynamicArray<int> a(3);

    a.Append(1);
    a.Append(2);
    a.Append(3);

    // // auto el = append(a.GetGenerator(), 4);
    auto el = a.GetGenerator();
    while (el->HasNext()) {
        std::cout << el->GetCurrent() << std::endl;
        el->Next();
    }
    

    return 0;
}