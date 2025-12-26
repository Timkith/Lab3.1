#pragma once

#include <string>

namespace Exception {
    class EndOfStreamException: public std::exception {
        constexpr static std::string message = "Stream was closed";
    public:
        [[nodiscard]] const char* what() const noexcept override {
            return message.c_str();
        }
    };
}

