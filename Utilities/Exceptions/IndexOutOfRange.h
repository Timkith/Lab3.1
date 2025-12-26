#pragma once

#include <string>

namespace Exception {
    class IndexOutOfRange: public std::exception {
        constexpr static std::string message = "Index out of range";
    public:
        [[nodiscard]] const char* what() const noexcept override {
            return message.c_str();
        }
    };
}
