#pragma once

#include <string>

namespace Exceptions
{
    // class IndexOutOfRange: public std::logic_error {
    // public:
    // IndexOutOfRange(const std::string& message): std::logic_error(message) {}
    //     // [[nodiscard]] const char* what() const noexcept override {
    //     //     return message;
    //     // }
    // };

    struct IndexOutOfRange : public std::exception
    {
        const char *what() const throw()
        {
            return "C++ Exception";
        }
    };
}
