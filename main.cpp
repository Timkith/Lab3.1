#include "Containers/DynamicArray.h"
#include "Sequences/Generator.h"
#include <iostream>

int main() {
    DynamicArray<int> a(3);
    a.Append(1);
    a.Append(2);
    a.Append(3);

    auto el = append(a.GetGenerator(), 4);
    while (el.HasNext()) {
        std::cout << el.GetCurrent() << std::endl;
    }

    return 0;
}