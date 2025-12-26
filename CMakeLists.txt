cmake_minimum_required(VERSION 3.28.6)
project(Timur_lab4)

set(CMAKE_CXX_STANDARD 23)

add_executable(Timur_lab4 main.cpp
        Utilities/Menu.h
        Sequences/LazySequence.h
        Sequences/Sequence.h
        Sequences/Generator.h
        Utilities/Option.h
        Utilities/Cardinal.h
        Utilities/Exceptions/EndOfStream.h
        Utilities/Exceptions/IndexOutOfRange.h
        Utilities/ExceptionsAll.h
        Containers/DynamicArray.h
        Utilities/Exceptions/InvalidIndex.h
        Utilities/Exceptions/InvalidNewSize.h

)
