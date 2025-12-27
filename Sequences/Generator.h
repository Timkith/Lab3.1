#pragma once

#include "SmartPtr.hpp"
#include "ExceptionsAll.h"

template<typename T>
class IGenerator {
public:
    virtual ~IGenerator() = default;

    virtual IGenerator<T>& Next() = 0;
    virtual T& GetCurrent() = 0;
    virtual bool HasNext() = 0;
};

template<class T>
class Generamble {
public:
    using up = smartptr::UniquePtr<IGenerator<T>>;
    virtual ~Generamble() = default;

    virtual up GetGenerator() = 0;
};

/*****
template <class T>
class AppendGenerator : public IGenerator<T> {
    IGenerator<T>&& _gen;
    T _value;
    bool _is_expired{};
public:
    AppendGenerator(IGenerator<T>&& generator, T& val) : _gen(generator), _value(val) {}

    IGenerator<T>&& Next() override {
        if (_gen.HasNext()) {
            _gen.Next();
        }
        if (!_gen.HasNext() && _is_expired == false) {
            _is_expired = true;
            _gen.Next();
        }
        return std::move(*this);
    }

    bool HasNext() override {
        if (!_gen.HasNext() && _is_expired) {
            return false;
        }
        return true;
    }


    T& GetCurrent() override {
        try {
            return _gen.GetCurrent();
        }
        catch (Exception::IndexOutOfRange& e) {
            if (_is_expired == false) return this->_value;
        }
        throw Exception::IndexOutOfRange();
    }
};

template<class T>
AppendGenerator<T> append(const IGenerator<T>& g, T val) {
    return AppendGenerator<T>{g, val};
}


template <class T>
class PrependGenerator : public IGenerator<T> {
    IGenerator<T>&& _gen;
    T _val;
    bool _is_expired{};
public:
    PrependGenerator(IGenerator<T>&& generator, T& value) : _gen(generator), _val(value) {}

    IGenerator<T>&& Next() override {
        if (!_is_expired && !_gen.HasNext()) {
            _gen.Next();
        }
        if (!_is_expired && _gen.HasNext()) {
            _is_expired =true;
            _gen.Next();
        }
        return std::move(*this);

    };
    bool HasNext() override {
        if (_gen.HasNext() && _is_expired) {
            return true;
        }
        return false;
    }

    T& GetCurrent() override {
        try {
            return _gen.GetCurrent();
        }
        catch (Exception :: IndexOutOfRange& e) {
            if(!_is_expired && _gen.HasNext()) return this -> _val;
        }
        throw Exception::IndexOutOfRange();
    }
};

template<class T>
AppendGenerator<T>&& prepend(IGenerator<T>&& g, T val) {
    return AppendGenerator{g, val};
}

// template <class T>
// class InsertAtGenerator : public IGenerator<T> {
//     IGenerator<T> _gen;
//     T& _val;
//     size_t _current_index {0};
//     size_t _index;
//     bool _is_expired{};
// public:
//     InsertAtGenerator(IGenerator<T> gen, T& val, size_t index) : _gen(gen), _val(val), _index(index) {}

//     InsertAtGenerator&& Next() override {
//         if (_current_index ==_index) {
//             _is_expired = true;
//             //_current_index = 0?
//         }
//         if (_gen.HasNext() && !_is_expired) {
//             _gen.Next();
//             _current_index++;
//         }
//         return *this;
//     }
//     bool HasNext() override {
//         if (_gen.HasNext() && !_is_expired) return true;
//         return false;
//     }

//     T& GetCurrent() override {
//         if (_is_expired) {
//             return this -> _val;
//         }
//         if (!_is_expired && _gen.HasNext()) return _gen.GetCurrent(); // condition is always true!!!

//         throw Exception :: IndexOutOfRange();
//     }
// };


template <class T>
class ConcatGenerator : public IGenerator<T> {
    IGenerator<T>&& _first;
    IGenerator<T>&& _second;
public:
    ConcatGenerator(IGenerator<T>&& left, IGenerator<T>&& right): _first{left}, _second{right} {}
    IGenerator<T>&& Next() override {  // ??
        if (_first.HasNext()) _first.Next();
        else if (_second.HasNext()) _second.Next();

        return *this;
    }
    bool HasNext() override {
        return _first.HasNext() || _second.HasNext();
    }
    T& GetCurrent() override {
        try {
            return _first.GetCurrent();
        }
        catch (Exception::IndexOutOfRange& e) {
            return _second.GetCurrent();
        }
    }
};

template <class T>
class SkipGenerator : public IGenerator<T> {
    IGenerator<T>&& _gen;
    size_t _start_index {};
    size_t _end_index ;
    bool _has_start_index;
    bool _is_expired {};
public:
    SkipGenerator(IGenerator<T>&& gen, size_t end) : _gen(gen), _end_index(end), _has_start_index(false) {}
    SkipGenerator(IGenerator<T>&& gen, size_t start, size_t end) : _gen(gen), _start_index(start), _end_index(end), _has_start_index(true) {}

    IGenerator<T>&& Next() override {
        // if (1)
        //     ;
    }

    bool HasNext() override {
        return true;
    }

    T& GetCurrent() override {

    }

};

//Next() in Concatgenerator about typename
//проверка на индексы должна быть за перделами реализации генератора?




*****/