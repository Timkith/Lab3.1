#pragma once

#include <memory>
#include "Generator.h"
#include "../Containers/DynamicArray.h"
#include "Sequence.h"

template<class T>
class LazySequence: public Sequence<T> {
private:
    Cardinal size;
    DynamicArray<T> seq;
    IGenerator generator;
public:
    LazySequence () : size(Cardinal :: finite(0)), seq(DynamicArray<T>()), generator() {}
    LazySequence (T* items, size_t count) : size(Cardinal :: finite(count)), seq(DynamicArray<T>(items, count)), generator() {}

};