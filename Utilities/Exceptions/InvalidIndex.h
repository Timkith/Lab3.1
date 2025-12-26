#pragma once

#include <string>

namespace Exception {
    class InvalidIndex: public std::exception {
        constexpr static std::string message = "Invalid index";
    public:
        [[nodiscard]] const char* what() const noexcept override {
            return message.c_str();
        }
    };
}
