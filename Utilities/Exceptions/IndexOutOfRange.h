#pragma once

#include <string>

namespace Exceptions
{
    struct IndexOutOfRange : public std::exception
    {
        const char *what() const throw()
        {
            return "Index out of range";
        }
    };
}
