#pragma once

#include "SmartPtr.hpp"
#include "ExceptionsAll.h"

template <typename T>
class IGenerator
{
public:
    virtual ~IGenerator() = default;

    virtual IGenerator<T> &Next() = 0;
    virtual const T &GetCurrent() const = 0;
    virtual bool HasNext() const = 0;
};

template <typename T>
using GeneratorT = smartptr::UniquePtr<IGenerator<T>>;

template <class T>
class Generamble
{
public:
    virtual ~Generamble() = default;

    virtual GeneratorT<T> GetGenerator() = 0;
};

template <class T>
class AppendGenerator : public IGenerator<T>
{
    using Generator = GeneratorT<T>;

    Generator _gen;
    T _value;
    bool _is_expired = false;

public:
    AppendGenerator(Generator g, T val) : _gen(smartptr::MoveRef(g)),
                                          _value(smartptr::MoveRef(val)),
                                          _is_expired(false)    {}

    IGenerator<T> &Next() override
    {
        if (_gen->HasNext())
        {
            _gen->Next();
            return *this;
        }
        if (!_is_expired)
        {
            _is_expired = true;
            return *this;
        }

        throw Exceptions::IndexOutOfRange();

        if (!_is_expired && _gen->HasNext())
        {
            _gen->Next();
            if (!_gen->HasNext())
            {
                _is_expired = true;
            }
            return *this;
        }

        if (_is_expired)
        {
            throw Exceptions::IndexOutOfRange();
        }

        _is_expired = true;
        return *this;
    }

    bool HasNext() const override
    {
        return _gen->HasNext() || !_is_expired;
    }

    const T &GetCurrent() const override
    {
        if (_gen->HasNext())
        {
            return _gen->GetCurrent();
        }

        if (!_is_expired)
        {
            return _value;
        }

        throw Exceptions::IndexOutOfRange();
    }
};

template <class T>
GeneratorT<T> append(GeneratorT<T> base, T v)
{
    return smartptr::MakeUnique<AppendGenerator<T>>(std::move(base), std::move(v));
}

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