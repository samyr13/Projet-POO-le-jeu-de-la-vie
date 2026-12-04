#pragma once
#include <stdexcept>
#include <string>

namespace jdv {

class ErreurFichier : public std::runtime_error {
public:
    explicit ErreurFichier(const std::string& message)
        : std::runtime_error(message) {}
};

} 