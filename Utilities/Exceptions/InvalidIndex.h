#pragma once

#include <string>

namespace Exceptions {
    class InvalidIndex: public std::exception {
    public:
        const char* what() const noexcept override {
            return"Invalid index";
        }
    };
}
