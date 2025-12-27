#include "DynamicArray.h"
#include "SmartPtr.hpp"
#include <iostream>

int main() {
    DynamicArray<int> a = {1,2,3};
    a.Append(4);
    a.Append(5);
    a.Append(6);

    // // auto el = append(a.GetGenerator(), 4);
    auto el = a.GetGenerator();

  

    while (el->HasNext()) {
        std::cout << el->GetCurrent() << std::endl;
        el->Next();
    }
    

    return 0;
}