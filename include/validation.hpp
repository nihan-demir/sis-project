#ifndef VALIDATION_HPP
#define VALIDATION_HPP

#include <string>
#include <cstddef>

int parseInteger(const std::string& input);
int validateID(const std::string& input);

std::string validateText(
    std::string value,
    std::size_t limit = 100
);

std::string validateEmail(const std::string& input);

#endif
