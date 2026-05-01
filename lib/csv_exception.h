//
// Created by kucer on 01.05.2026.
//

#pragma once

#include <format>

namespace csv {
    class CSVException : public std::runtime_error {
    public:
        explicit CSVException(const std::string& message)
            : std::runtime_error(message) {}

        template<typename... Args>
        static CSVException format(std::format_string<Args...> fmt, Args&&... args) {
            return CSVException(std::format(fmt, std::forward<Args>(args)...));
        }
    };
}
