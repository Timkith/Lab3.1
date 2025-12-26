#pragma once

#include <iostream>
#include "../Utilities/Cardinal.h"
#include "Generator.h"


using namespace std;

template <class T>
class Sequence : public Generamble<T> {
public:
    virtual ~Sequence() = default;
    virtual T GetFirst() const = 0;
    virtual T GetLast() const = 0;
    virtual T Get(size_t index) const = 0;
    [[nodiscard]] virtual Cardinal GetLength() const = 0;
    virtual Sequence<T>* GetSubsequence(size_t startIndex, size_t endIndex) const = 0;
    virtual Sequence<T>* Append(const T& item) = 0;
    virtual Sequence<T>* Prepend(const T& item) = 0;
    virtual Sequence<T>* InsertAt(const T& item, size_t index) = 0;
    virtual Sequence<T>* Concat(const Sequence<T>* list) = 0;
    virtual Sequence<T>* Clone() = 0;
    IGenerator<T> GetIGenerator() override = 0;

private:
    template<class T>
    class SequenceGenerator : IGenerator<T> {

    };
};


