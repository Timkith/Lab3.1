#pragma once

#include <string>

namespace Exception {
    class InvalidNewSize: public std::exception {
        constexpr static std::string message = "Invalid new size";
    public:
        [[nodiscard]] const char* what() const noexcept override {
            return message.c_str();
        }
    };
}
