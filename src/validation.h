#pragma once

#include <stdexcept>
#include <string>

inline void validateName(const std::string& name) {
    bool content = false;
    for (unsigned char ch : name) {
        if (ch < 32 || ch == 127) {
            throw std::invalid_argument("control character in name");
        }
        content = content || ch != ' ';
    }
    if (!content) {
        throw std::invalid_argument("empty equipment name");
    }
}
