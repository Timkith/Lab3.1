#include "DynamicArray.h"
#include "SmartPtr.hpp"
#include <iostream>

using namespace containers;

int main() {

    DynamicArray<int> a;
    auto aa = append(a.GetGenerator(), 1);
    for (auto ag=smartptr::MoveRef(aa); ag->HasNext(); ag->Next()) {
        std::cout << ag->GetCurrent() << std::endl;
    }


    DynamicArray<int> arr = {1,2,3,4,5,6,7};
    auto ag = append(append(arr.GetGenerator(), 777), 88);
      while (ag->HasNext()) {
        std::cout << ag->GetCurrent() << std::endl;
        ag->Next();
    }

    for (auto ag=append(arr.GetGenerator(), 128); ag->HasNext(); ag->Next()) {
        std::cout << ag->GetCurrent() << std::endl;
    }

    return 0;
}