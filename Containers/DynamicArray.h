#pragma once

#include "../Utilities/ExceptionsAll.h"
#include "../Sequences/Generator.h"


template <class T>
class DynamicArray : public Generamble<T> {
    T* data;
    size_t size;
    size_t capacity;
public:
    DynamicArray(): size(0), capacity(10) {
        data = new T[capacity];}

    DynamicArray(T* items, size_t size): size(size), capacity(size) {
        data = new T[capacity];
        for (size_t i = 0; i < size; i++) {
            data[i] = items[i];
        }}

    DynamicArray(size_t size): size(0), capacity(size) {
        data = new T[capacity];}

    DynamicArray(const DynamicArray<T>& other) {
        size = other.size;
        capacity = other.capacity;
        data = new T[capacity];

        for (size_t i = 0; i < size; i++) {
            data[i] = other.data[i];
        }
    }

    ~DynamicArray() override { delete[] data; }

    void Append(const T& item) {
        if (size == capacity) {
            Resize(capacity * 2);
        }
        data[size] = item;
        size++;
    }

    T Get(const size_t index) const {
        if (index >= size) {
            throw Exception :: InvalidIndex();
        }
        return data[index];
    }

    [[nodiscard]] size_t GetLength() const {return size;}

    void Set(const size_t index, const T & value) {
        if (index >= size) {
            throw Exception :: InvalidIndex();
        }
        data[index] = value;
    }

    void Resize(size_t newSize) {
        if (newSize < size) {
            throw Exception :: InvalidNewSize();
        }
        T* newData = new T[newSize];
        for (size_t i = 0; i < size; i++) {
            newData[i] = data[i];
        }
        delete[] data;
        data = newData;
        capacity = newSize;
    }

    DynamicArray& operator=(const DynamicArray<T>& other) {
        if (this != &other) {
            delete[] data;
            size = other.size;
            capacity = other.capacity;
            data = new T[capacity];
            for (size_t i = 0; i < size; i++) {
                data[i] = other.data[i];
            }
        }
        return *this;}

    T& operator[](size_t index) {
        if (index >= size)
            throw Exception :: InvalidIndex();
        return data[index];
    }

    typename DynamicArray::DynamicArrayGenerator GetGenerator() override {
        return static_cast<IGenerator<T>>(DynamicArrayGenerator(this ->data));
    }

private:
    class DynamicArrayGenerator : public IGenerator<T> {
        DynamicArrayGenerator& data;
        size_t pos{};
    public:
        DynamicArrayGenerator(DynamicArray<T>& data) : data(data) {}
        DynamicArrayGenerator(T* data, size_t size) : data(data) {}

        IGenerator<T> Next() override {
            if (this -> HasNext()) {
                pos++;
                return *this;
            }
            throw Exception::IndexOutOfRange();
        }

        T& GetCurrent() override {
            if (pos >= data.size) throw Exception :: IndexOutOfRange();
            return data.GetCurrent();
        }

        bool HasNext() override {
            return pos < data.size;
        };

    };
};



